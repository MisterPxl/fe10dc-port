/* Replacement movies (docs/port/HD_MOVIES.md).

   The game's THP player keeps running unchanged: it reads the .thp, plays the sound and decides
   which frame is due. When an enabled mod has videos/<name>.webm, a worker thread decodes that
   file ahead, and the draw function (rI movieFrameQuadDraw) binds the decoded planes instead of the THP
   planes. The picture is chosen by the time of the THP frame on screen, so it cannot drift from
   the sound, pausing and skipping work as before, and the file may have another frame rate.

   Pictures are handed over exactly like the THP decoder's: three GX-tiled I8 planes in full-range
   BT.601, which the game's own TEV setup turns into RGB.

   The file's sound (Opus) takes the place of the samples the THP audio decoder has just written
   for a frame (rI movieDecodeFrameAudio), at the rate of the .thp. Everything behind that point (volume, fades,
   the clock that paces the pictures) stays the game's. */
#include "fe10/hdmovie.h"

#if FE10_HD_MOVIES
#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cmath>
#include <chrono>
#include <condition_variable>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <dirent.h>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#ifndef _WIN32
#include <signal.h>
#endif

#include <nestegg/nestegg.h>
#include <opus_multistream.h>
#include <vpx/vp8dx.h>
#include <vpx/vpx_decoder.h>

FILE* fe10_fopen_utf8(const std::string& path);   /* dvd_rvl.cpp */

namespace {
constexpr size_t kAhead = 8;      /* decoded pictures waiting for their time */
constexpr size_t kRetired = 4;    /* pictures already shown that the GX layer may still read */
constexpr unsigned kMaxDim = 4096;
constexpr double kFirstWait = 0.5;   /* seconds the first draw waits for the first picture */
constexpr double kBackJump = 0.25;   /* the THP time went back this far: the movie looped */

struct Picture {
    double pts = 0;
    int w = 0, h = 0;
    std::vector<uint8_t> y, u, v;
};
using PicturePtr = std::unique_ptr<Picture>;

/* ---- conversion ---- */

/* YCbCr of the file -> full-range BT.601, 16.16 fixed point */
struct Matrix {
    int yOff, yy, ycb, ycr;   /* Y' */
    int bb, br, rb, rr;       /* Cb' from Cb/Cr, Cr' from Cb/Cr */
};
Matrix matrixFor(const vpx_image_t* im) {
    const bool full = im->range == VPX_CR_FULL_RANGE;
    bool bt709 = im->d_h >= 720;   /* not marked in the file: the usual rule */
    if (im->cs == VPX_CS_BT_709) bt709 = true;
    else if (im->cs == VPX_CS_BT_601 || im->cs == VPX_CS_SMPTE_170) bt709 = false;
    const double ys = full ? 1.0 : 255.0 / 219.0, cs = full ? 1.0 : 255.0 / 224.0;
    auto fx = [](double d) { return (int)(d * 65536.0 + (d < 0 ? -0.5 : 0.5)); };
    Matrix m;
    m.yOff = full ? 0 : 16;
    m.yy = fx(ys);
    if (bt709) {
        /* BT.709 YCbCr -> RGB -> BT.601 YCbCr, multiplied out */
        m.ycb = fx(0.10158 * cs), m.ycr = fx(0.19608 * cs);
        m.bb = fx(0.98985 * cs), m.br = fx(-0.11065 * cs);
        m.rb = fx(-0.07245 * cs), m.rr = fx(0.98340 * cs);
    } else {
        m.ycb = m.ycr = m.br = m.rb = 0;
        m.bb = m.rr = fx(cs);
    }
    return m;
}
inline uint8_t clamp8(int v) { return (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v); }

/* a row of an I8 texture: 8x4 blocks */
inline void tileRow(uint8_t* dst, const uint8_t* row, int w, int y) {
    const int blocks = (w + 7) / 8;
    uint8_t* d = dst + (size_t)(y / 4) * blocks * 32 + (y % 4) * 8;
    for (int b = 0; b < blocks; b++) memcpy(d + (size_t)b * 32, row + b * 8, 8);
}
size_t tiledSize(int w, int h) { return (size_t)((w + 7) / 8) * ((h + 3) / 4) * 32; }

void convert(const vpx_image_t* im, Picture& p) {
    const Matrix m = matrixFor(im);
    const int w = (int)(im->d_w & ~1u), h = (int)(im->d_h & ~1u), cw = w / 2, ch = h / 2;
    p.w = w;
    p.h = h;
    p.y.resize(tiledSize(w, h));
    p.u.resize(tiledSize(cw, ch));
    p.v.resize(tiledSize(cw, ch));
    /* chroma step per output sample (files with 4:4:4 / 4:2:2 / 4:4:0 chroma are thinned out) */
    const int sx = im->x_chroma_shift ? 1 : 2, sy = im->y_chroma_shift ? 1 : 2;
    std::vector<uint8_t> row((size_t)w + 16), rowU((size_t)cw + 16), rowV((size_t)cw + 16);
    std::vector<int> add((size_t)cw);
    for (int cy = 0; cy < ch; cy++) {
        const uint8_t* cb = im->planes[VPX_PLANE_U] + (ptrdiff_t)im->stride[VPX_PLANE_U] * cy * sy;
        const uint8_t* cr = im->planes[VPX_PLANE_V] + (ptrdiff_t)im->stride[VPX_PLANE_V] * cy * sy;
        for (int x = 0; x < cw; x++) {
            const int b = cb[x * sx] - 128, r = cr[x * sx] - 128;
            rowU[x] = clamp8(128 + ((m.bb * b + m.br * r + 32768) >> 16));
            rowV[x] = clamp8(128 + ((m.rb * b + m.rr * r + 32768) >> 16));
            add[x] = m.ycb * b + m.ycr * r + 32768;
        }
        tileRow(p.u.data(), rowU.data(), cw, cy);
        tileRow(p.v.data(), rowV.data(), cw, cy);
        for (int k = 0; k < 2; k++) {
            const uint8_t* s = im->planes[VPX_PLANE_Y] + (ptrdiff_t)im->stride[VPX_PLANE_Y] * (cy * 2 + k);
            for (int x = 0; x < cw; x++) {
                row[x * 2] = clamp8((m.yy * (s[x * 2] - m.yOff) + add[x]) >> 16);
                row[x * 2 + 1] = clamp8((m.yy * (s[x * 2 + 1] - m.yOff) + add[x]) >> 16);
            }
            tileRow(p.y.data(), row.data(), w, cy * 2 + k);
        }
    }
}

/* ---- WebM file ---- */

int64_t ioRead(void* buf, size_t n, void* f) {
    const size_t got = fread(buf, 1, n, (FILE*)f);
    return got == 0 && ferror((FILE*)f) ? -1 : (int64_t)got;
}
int ioSeek(int64_t off, int whence, void* f) {
    const int w = whence == NESTEGG_SEEK_SET ? SEEK_SET : whence == NESTEGG_SEEK_CUR ? SEEK_CUR : SEEK_END;
#ifdef _WIN32
    return _fseeki64((FILE*)f, off, w);
#else
    return fseeko((FILE*)f, (off_t)off, w);
#endif
}
int64_t ioTell(void* f) {
#ifdef _WIN32
    return _ftelli64((FILE*)f);
#else
    return (int64_t)ftello((FILE*)f);
#endif
}

void blockGameSignals(bool on);

/* one input file with its first track of a kind */
struct WebM {
    ~WebM() { close(); }
    std::string open(const std::string& path) {   /* "" or what is wrong */
        close();
        f = fe10_fopen_utf8(path);
        if (!f) return "cannot be opened";
        nestegg_io io{ioRead, ioSeek, ioTell, f};
        if (nestegg_init(&ctx, io, nullptr, -1) != 0) {
            ctx = nullptr;
            return "is not a WebM file";
        }
        return "";
    }
    bool pick(int type) {
        unsigned n = 0;
        nestegg_track_count(ctx, &n);
        for (track = 0; track < n; track++)
            if (nestegg_track_type(ctx, track) == type) return true;
        return false;
    }
    /* next packet of the track: 1, 0 = end of the file, -1 = error */
    int packet(nestegg_packet** pkt) {
        for (;;) {
            *pkt = nullptr;
            const int r = nestegg_read_packet(ctx, pkt);
            if (r <= 0) return r;
            unsigned t = 0;
            nestegg_packet_track(*pkt, &t);
            if (t == track) return 1;
            nestegg_free_packet(*pkt);
        }
    }
    void close() {
        if (ctx) nestegg_destroy(ctx);
        ctx = nullptr;
        if (f) fclose(f);
        f = nullptr;
    }
    FILE* f = nullptr;
    nestegg* ctx = nullptr;
    unsigned track = 0;
};

class Reader {
public:
    ~Reader() {
        if (decOpen) vpx_codec_destroy(&dec);
    }
    /* "" = opened, else what is wrong with the file */
    std::string open(const std::string& path) {
        const std::string err = in.open(path);
        if (!err.empty()) return err;
        if (!in.pick(NESTEGG_TRACK_VIDEO)) return "has no video track";
        const int id = nestegg_track_codec_id(in.ctx, in.track);
        if (id != NESTEGG_CODEC_VP8 && id != NESTEGG_CODEC_VP9) return "is not VP8 or VP9 video";
        nestegg_video_params vp;
        if (nestegg_track_video_params(in.ctx, in.track, &vp) != 0) return "has no video size";
        if (vp.width < 16 || vp.height < 16 || vp.width > kMaxDim || vp.height > kMaxDim)
            return "has an unsupported size (up to 4096x4096)";
        vpx_codec_dec_cfg_t cfg{};
        cfg.threads = std::clamp(std::thread::hardware_concurrency(), 2u, 9u) - 1;
        if (vpx_codec_dec_init(&dec, id == NESTEGG_CODEC_VP8 ? vpx_codec_vp8_dx() : vpx_codec_vp9_dx(), &cfg, 0) !=
            VPX_CODEC_OK)
            return "cannot be decoded";
        decOpen = true;
        if (id == NESTEGG_CODEC_VP9) vpx_codec_control(&dec, VP9D_SET_ROW_MT, 1);
        return "";
    }
    /* next video packet, decoded: 1 = *im is a picture (valid until the next call) or null when the
       packet shows nothing, 0 = end of the file, -1 = error */
    int next(const vpx_image_t** im, double* pts) {
        *im = nullptr;
        nestegg_packet* pkt;
        const int r = in.packet(&pkt);
        if (r <= 0) return r;
        uint64_t ns = 0;
        nestegg_packet_tstamp(pkt, &ns);
        *pts = (double)ns / 1e9;
        unsigned chunks = 0;
        nestegg_packet_count(pkt, &chunks);
        bool ok = true;
        for (unsigned i = 0; i < chunks && ok; i++) {
            unsigned char* data;
            size_t len;
            ok = nestegg_packet_data(pkt, i, &data, &len) == 0 &&
                 vpx_codec_decode(&dec, data, (unsigned)len, nullptr, 0) == VPX_CODEC_OK;
            vpx_codec_iter_t it = nullptr;
            while (vpx_image_t* got = vpx_codec_get_frame(&dec, &it)) *im = got;
        }
        nestegg_free_packet(pkt);
        return ok ? 1 : -1;
    }

private:
    WebM in;
    vpx_codec_ctx_t dec{};
    bool decOpen = false;
};

/* ---- sound ---- */

/* The whole track is decoded in the background, much faster than it plays, and kept (48 kHz
   stereo, 11.5 MB a minute): the title movie loops, and reading ahead needs no bookkeeping. */
class Sound {
public:
    explicit Sound(std::string path) : path(std::move(path)) {
        blockGameSignals(true);
        th = std::thread([this] { work(); });
        blockGameSignals(false);
    }
    ~Sound() {
        stop();
        th.join();
    }
    void stop() {
        std::lock_guard<std::mutex> l(mu);
        quit = true;
        cv.notify_all();
    }
    /* n sample pairs (right first) for THP frame `frame`; false = keep the original */
    bool fill(int frame, double fps, int16_t* out, unsigned n, unsigned rate) {
        /* pos: 48 kHz position of the next sample. The frames' samples follow each other without
           gaps, but they are not exactly 1/fps long together (gop, gop_no_g: 0.09 % more, 0.17 s at
           the end), so the reading speed follows the frame's time a little (at most 0.5 %, not
           audible). A frame far away from the position is a loop */
        const double want = frame / fps * kRate;
        if (std::fabs(pos - want) > 0.05 * kRate) pos = want;
        const double span = (double)n * kRate / rate;
        const double step = (span + std::clamp((want - pos) * 0.02, -0.005 * span, 0.005 * span)) / n;
        const double from = pos;
        pos += step * n;
        prepare(rate);
        const int64_t last = (int64_t)pos + kTaps;   /* input needed */
        std::unique_lock<std::mutex> l(mu);
        cv.wait_for(l, std::chrono::duration<double>(kFirstWait),
                    [&] { return none || ended || quit || (int64_t)pcm.size() / 2 >= last; });
        const int64_t have = (int64_t)pcm.size() / 2;
        if (none || (!ended && have < last)) return false;
        /* a track that ends a little early is silent to the end, a short file gives way to the
           original (as its picture does) */
        if (from > (double)(have + kRate / 2)) return false;
        for (unsigned i = 0; i < n; i++) {
            const double at = from + step * i;
            const int64_t base = (int64_t)at;
            const double phase = (at - (double)base) * kPhases;
            const int row = (int)phase;
            const float mix = (float)(phase - row);
            const float* k = &kernel[(size_t)row * kTaps];
            float a = 0, b = 0;
            for (int j = 0; j < kTaps; j++) {
                const int64_t s = base - kTaps / 2 + 1 + j;
                if (s < 0 || s >= have) continue;
                const float c = k[j] + (k[j + kTaps] - k[j]) * mix;
                a += c * pcm[(size_t)s * 2];
                b += c * pcm[(size_t)s * 2 + 1];
            }
            out[i * 2] = clamp16(b);
            out[i * 2 + 1] = clamp16(a);
        }
        return true;
    }

private:
    static constexpr int64_t kRate = 48000;
    static constexpr int kTaps = 48, kPhases = 256;
    static constexpr size_t kMaxPairs = (size_t)kRate * 60 * 15;
    static int16_t clamp16(float v) { return (int16_t)std::lround(std::clamp(v, -32768.0f, 32767.0f)); }
    /* windowed-sinc interpolation 48 kHz -> rate: coefficients for kPhases positions between two
       samples (and the next sample itself), interpolated in between */
    void prepare(unsigned rate) {
        if (rate == kernelRate) return;
        kernelRate = rate;
        const double cut = std::min(1.0, (double)rate / kRate) * 0.94, pi = 3.14159265358979323846;
        kernel.assign((size_t)(kPhases + 1) * kTaps, 0);
        for (int p = 0; p <= kPhases; p++) {
            double sum = 0;
            float* k = &kernel[(size_t)p * kTaps];
            for (int j = 0; j < kTaps; j++) {
                const double x = j - (kTaps / 2 - 1) - (double)p / kPhases, w = x / (kTaps / 2);
                const double sinc = x == 0 ? cut : std::sin(pi * cut * x) / (pi * x);
                const double win = std::fabs(w) >= 1 ? 0 : 0.42 + 0.5 * std::cos(pi * w) + 0.08 * std::cos(2 * pi * w);
                k[j] = (float)(sinc * win);
                sum += k[j];
            }
            for (int j = 0; j < kTaps; j++) k[j] = (float)(k[j] / sum);
        }
    }
    void finish(const char* why) {   /* why: no sound to play from this file */
        if (why) fprintf(stderr, "fe10: movie %s %s; the game's sound is played\n", path.c_str(), why);
        std::lock_guard<std::mutex> l(mu);
        (why ? none : ended) = true;
        cv.notify_all();
    }
    void work() {
        WebM in;
        if (!in.open(path).empty()) return finish("has no readable sound");
        if (!in.pick(NESTEGG_TRACK_AUDIO)) return finish("has no sound");
        if (nestegg_track_codec_id(in.ctx, in.track) != NESTEGG_CODEC_OPUS) return finish("has no Opus sound");
        /* OpusHead: channels, samples to drop at the start, gain, channel mapping */
        unsigned char* head = nullptr;
        size_t len = 0;
        if (nestegg_track_codec_data(in.ctx, in.track, 0, &head, &len) != 0 || len < 19 ||
            memcmp(head, "OpusHead", 8) != 0)
            return finish("has damaged sound");
        const int ch = head[9], family = head[18];
        const int64_t skip = head[10] | head[11] << 8;
        const double gain = std::pow(10.0, (int16_t)(head[16] | head[17] << 8) / (20.0 * 256));
        int streams = 1, coupled = ch == 2;
        unsigned char map[8] = {0, 1};
        if (ch < 1 || ch > 8 || family > 1 || (family == 0 && ch > 2) || (family == 1 && len < 21u + ch))
            return finish("has an unsupported number of sound channels");
        if (family == 1) {
            streams = head[19];
            coupled = head[20];
            memcpy(map, head + 21, (size_t)ch);
        }
        /* to stereo; Vorbis channel order. The centre and the surrounds go in at -3 dB, the bass
           channel is left out, and the sum is scaled so that it cannot clip */
        static const char* const kOrder[9] = {"", "C", "LR", "LCR", "LRlr", "LCRlr", "LCRlr-", "LCRlrc-", "LCRlrlr-"};
        float l[8], r[8], total = 0;
        for (int c = 0; c < ch; c++) {
            const char o = kOrder[ch][c];
            l[c] = o == 'L' ? 1.0f : o == 'l' || (o == 'C' && ch > 1) ? 0.7071f : o == 'C' ? 1.0f : o == 'c' ? 0.5f : 0.0f;
            r[c] = o == 'R' ? 1.0f : o == 'r' || (o == 'C' && ch > 1) ? 0.7071f : o == 'C' ? 1.0f : o == 'c' ? 0.5f : 0.0f;
            total += l[c];
        }
        const float scale = (float)(32768.0 * gain / total);
        int err = 0;
        OpusMSDecoder* dec = opus_multistream_decoder_create((int)kRate, ch, streams, coupled, map, &err);
        if (!dec || err != OPUS_OK) return finish("has damaged sound");
        std::vector<float> buf((size_t)5760 * ch);
        std::vector<int16_t> pairs;
        int64_t at = 0;        /* 48 kHz position of the next decoded sample in the movie */
        bool first = true;
        for (;;) {
            nestegg_packet* pkt;
            if (in.packet(&pkt) <= 0) break;
            uint64_t ns = 0;
            nestegg_packet_tstamp(pkt, &ns);
            const int64_t stamp = (int64_t)std::llround((double)ns * kRate / 1e9) - skip;
            if (first || stamp - at > kRate / 20) at = stamp;   /* a gap in the track (stamps are rounded to 1 ms) */
            unsigned chunks = 0;
            nestegg_packet_count(pkt, &chunks);
            for (unsigned i = 0; i < chunks; i++) {
                unsigned char* data;
                size_t n;
                if (nestegg_packet_data(pkt, i, &data, &n) != 0) continue;
                int got = opus_multistream_decode_float(dec, data, (opus_int32)n, buf.data(), 5760, 0);
                if (got < 0) got = opus_multistream_decode_float(dec, nullptr, 0, buf.data(), 960, 0);   /* damaged: conceal */
                if (got <= 0) continue;
                pairs.clear();
                for (int s = 0; s < got; s++) {
                    float a = 0, b = 0;
                    for (int c = 0; c < ch; c++) a += buf[(size_t)s * ch + c] * l[c], b += buf[(size_t)s * ch + c] * r[c];
                    pairs.push_back(clamp16(a * scale));
                    pairs.push_back(clamp16(b * scale));
                }
                std::lock_guard<std::mutex> g(mu);
                const int64_t end = at + got;
                if (end > 0 && (size_t)end <= kMaxPairs) {
                    if ((int64_t)pcm.size() / 2 < end) pcm.resize((size_t)end * 2);
                    const int64_t cut = std::max<int64_t>(0, -at);
                    memcpy(&pcm[(size_t)(at + cut) * 2], &pairs[(size_t)cut * 2], (size_t)(got - cut) * 4);
                }
                at = end;
                first = false;
                cv.notify_all();
            }
            nestegg_free_packet(pkt);
            std::lock_guard<std::mutex> g(mu);
            if (quit) break;
        }
        opus_multistream_decoder_destroy(dec);
        finish(nullptr);
    }

    const std::string path;
    std::mutex mu;
    std::condition_variable cv;
    std::vector<int16_t> pcm;   /* left, right */
    bool quit = false, none = false, ended = false;
    /* game thread only */
    double pos = 0;
    unsigned kernelRate = 0;
    std::vector<float> kernel;
    std::thread th;
};

/* ---- one running movie ---- */

/* os_rvl.cpp interrupts game threads with signals; the worker threads (and the decoder's helpers,
   which inherit the mask) are none. Called around the start of a thread. */
void blockGameSignals(bool on) {
#ifndef _WIN32
    static thread_local sigset_t old;
    if (on) {
        sigset_t block;
        sigemptyset(&block);
        sigaddset(&block, SIGUSR1);
        sigaddset(&block, SIGUSR2);
        pthread_sigmask(SIG_BLOCK, &block, &old);
    } else {
        pthread_sigmask(SIG_SETMASK, &old, nullptr);
    }
#else
    (void)on;
#endif
}

class Movie {
public:
    Movie(std::string path, double fps) : sound(path), path(std::move(path)), fps(fps) {
        blockGameSignals(true);
        th = std::thread([this] { work(); });
        blockGameSignals(false);
    }
    ~Movie() {
        stop();
        th.join();
    }
    void stop() {
        sound.stop();
        std::lock_guard<std::mutex> l(mu);
        quit = true;
        cv.notify_all();
    }
    /* sound only goes with a picture: not from a file whose video cannot be played */
    bool playable() {
        std::unique_lock<std::mutex> l(mu);
        cv.wait_for(l, std::chrono::duration<double>(kFirstWait), [this] { return started || ended || failed; });
        return started && !failed;
    }
    Sound sound;
    double rate() const { return fps; }
    /* the picture for THP frame `frame`; null = draw the original */
    Picture* at(int frame) {
        const double t = frame / fps, half = 0.5 / fps;
        std::unique_lock<std::mutex> l(mu);
        if (failed) return nullptr;
        if (t < now - kBackJump) {   /* looped: decode from the start again */
            for (PicturePtr& p : ready) pool.push_back(std::move(p));
            ready.clear();
            restart = true;
            ended = false;   /* the last picture stays until the first one is there again */
        }
        now = t;
        cv.notify_all();
        if (!cur && ready.empty() && !ended && !waited) {
            waited = true;
            cv.wait_for(l, std::chrono::duration<double>(kFirstWait),
                        [this] { return !ready.empty() || ended || failed; });
        }
        while (!ready.empty() && ready.front()->pts <= t + half) {
            retire();
            cur = std::move(ready.front());
            ready.pop_front();
        }
        cv.notify_all();
        /* past the end of a file that is shorter than the THP */
        if (cur && ended && ready.empty() && t > cur->pts + 0.25) return nullptr;
        return cur.get();
    }

private:
    void retire() {
        if (!cur) return;
        old.push_back(std::move(cur));
        while (old.size() > kRetired) {
            pool.push_back(std::move(old.front()));
            old.pop_front();
        }
    }
    void fail(const char* what) {
        fprintf(stderr, "fe10: movie %s %s; the original is shown\n", path.c_str(), what);
        std::lock_guard<std::mutex> l(mu);
        failed = true;
        cv.notify_all();
    }
    void work() {
        std::unique_ptr<Reader> rd;
        for (;;) {
            double due;
            PicturePtr p;
            {
                std::unique_lock<std::mutex> l(mu);
                cv.wait(l, [this] { return quit || restart || (!ended && ready.size() < kAhead); });
                if (quit) return;
                if (restart) {
                    restart = false;
                    rd.reset();
                }
                due = now;
                if (!pool.empty()) {
                    p = std::move(pool.back());
                    pool.pop_back();
                }
            }
            if (!rd) {
                rd = std::make_unique<Reader>();
                const std::string err = rd->open(path);
                if (!err.empty()) return fail(err.c_str());
            }
            const vpx_image_t* im;
            double pts;
            const int r = rd->next(&im, &pts);
            if (r < 0) return fail("has a damaged or unsupported picture");
            if (r > 0 && im) {
                if (im->fmt & VPX_IMG_FMT_HIGHBITDEPTH || im->d_w > kMaxDim || im->d_h > kMaxDim ||
                    im->d_w < 16 || im->d_h < 16 || im->cs == VPX_CS_SRGB)
                    return fail("has an unsupported picture format (8-bit YUV is needed)");
                /* far behind (slow machine, turbo): decode on, but only convert now and then */
                if (pts < due - 0.1 && ++skipped % 8) im = nullptr;
            }
            if (r > 0 && im) {
                if (!p) p = std::make_unique<Picture>();
                convert(im, *p);
                p->pts = pts;
            }
            std::lock_guard<std::mutex> l(mu);
            if (restart || r == 0 || !im) {
                if (p) pool.push_back(std::move(p));
                if (r == 0 && !restart) ended = true;
            } else {
                ready.push_back(std::move(p));
                started = true;
            }
            cv.notify_all();
        }
    }

    const std::string path;
    const double fps;
    std::mutex mu;
    std::condition_variable cv;
    std::deque<PicturePtr> ready, old;
    std::vector<PicturePtr> pool;
    PicturePtr cur;
    double now = 0;
    unsigned skipped = 0;   /* worker only */
    bool started = false, waited = false, quit = false, restart = false, ended = false, failed = false;
    std::thread th;
};

/* game thread only. A closed movie stays until the next one closes: its last picture may still
   be queued in the GX layer. */
auto& gMovie = *new std::unique_ptr<Movie>;    /* never destroyed: game threads run until the process ends */
auto& gClosed = *new std::unique_ptr<Movie>;

std::string lower(std::string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}
std::vector<std::string> listDir(const std::string& dir) {
    std::vector<std::string> out;
    if (DIR* d = opendir(dir.c_str())) {
        while (dirent* e = readdir(d))
            if (e->d_name[0] != '.') out.push_back(e->d_name);
        closedir(d);
    }
    std::sort(out.begin(), out.end());
    return out;
}
std::string gMod;                       /* the mod the running movie comes from */
std::atomic<bool> gModOff{false};       /* switched off in the menu while its movie runs */

bool shown() { return !gModOff && strcmp(fe10_setting("textures.movies", "hd"), "original") != 0; }

/* videos/<name>.webm of the first mod that has it and is switched on / off: in the order of the mod
   manager when the player set one, else by folder name */
std::string findVideo(const std::string& name, bool on, std::string& mod) {
    const std::string mods = fe10_mods_dir(), want = lower(name) + ".webm";
    if (fe10_session_mods_disabled()) return "";
    auto found = fe10::mods::discover(mods);
    std::sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.id < b.id; });
    if (const auto order = fe10::mods::read_order(); !order.empty()) fe10::mods::order_by_priority(found, order, true);
    for (const auto& manifest : found) {
        if (fe10::mods::enabled(manifest) != on) continue;
        const std::string& id = manifest.id;
        const std::string dir = fe10::mods::active_root(mods, manifest, fe10::mods::selected_variant(manifest)) + "/videos";
        for (const std::string& f : listDir(dir))
            if (lower(f) == want) {
                mod = id;
                return dir + "/" + f;
            }
    }
    return "";
}
}  // namespace

extern "C" {
void fe10_hdmovie_close(void) {
    if (!gMovie) return;
    gMovie->stop();
    gClosed = std::move(gMovie);
}
void fe10_hdmovie_open(const char* name, const float* fps) {
    fe10_hdmovie_close();
    std::string n = name;
    n.erase(0, n.find_last_of('/') + 1);   /* npos + 1 = 0 */
    n.erase(std::min(n.size(), n.find_last_of('.')));
    std::string path = findVideo(n, true, gMod);
    gModOff = path.empty();
    /* a mod that is off runs along unseen, so that it can be switched on in the middle of the movie */
    if (path.empty()) path = findVideo(n, false, gMod);
    if (path.empty() || !(*fps > 1.0f && *fps < 240.0f)) return;
    fprintf(stderr, "fe10: movie %s -> %s\n", name, path.c_str());
    gMovie = std::make_unique<Movie>(path, *fps);
}
int fe10_hdmovie_planes(int frame, void** y, void** u, void** v, int* w, int* h) {
    if (!gMovie || frame < 0) return 0;
    Picture* p = gMovie->at(frame);
    /* checked last, so that the switch works in the middle of a movie */
    if (!p || !shown()) return 0;
    *y = p->y.data();
    *u = p->u.data();
    *v = p->v.data();
    *w = p->w;
    *h = p->h;
    return 1;
}
void fe10_hdmovie_switch(const char* mod, int on) {
    if (gMod == mod) gModOff = !on;
}
int fe10_hdmovie_active(void) {
    return gMovie && shown() && gMovie->playable();
}
void fe10_hdmovie_audio(int frame, void* pairs, unsigned n, unsigned rate) {
    if (!gMovie || frame < 0 || !n || rate < 8000 || rate > 48000 || !gMovie->playable()) return;
    if (!shown() || strcmp(fe10_setting("textures.movie_sound", "video"), "game") == 0) return;
    gMovie->sound.fill(frame, gMovie->rate(), (int16_t*)pairs, n, rate);
}
}

#else   /* build without the decoder */
extern "C" {
void fe10_hdmovie_open(const char*, const float*) {}
void fe10_hdmovie_close(void) {}
int fe10_hdmovie_planes(int, void**, void**, void**, int*, int*) { return 0; }
void fe10_hdmovie_audio(int, void*, unsigned, unsigned) {}
int fe10_hdmovie_active(void) { return 0; }
void fe10_hdmovie_switch(const char*, int) {}
}
#endif
