/* snd_play: offline test of the host sound engine (port/rvl-extra/snd_engine.cpp).
   Plays sounds of the game's archive by label, one after another, and writes the mix to a
   32 kHz stereo WAV (faster than real time; no device).

     snd_play <disc files dir> <out.wav> LABEL[@seconds] ...

   A label that does not end by itself (looping music) is stopped with a 1 s fade after
   `seconds` (default 8). Example:
     snd_play orig/RFEE01/files /tmp/t.wav SE1_SYS_TITLE_LOGO1 STRM_BGM_TITLE@20 */
#include "../rvl-extra/snd_engine.h"
#include "../rvl-extra/snd_fx.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static bool gDone;
static void onFinished(snd::Sound*, void*) { gDone = true; }

int main(int argc, char** argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: %s <files dir> <out.wav> LABEL[@seconds] ...\n", argv[0]);
        return 2;
    }
    std::string arc = std::string(argv[1]) + "/Sound/sound_us.brsar";
    if (!snd::init(arc.c_str())) return 1;
    /* the game's effect setup (soundSystemInit): reverb on AUX A, chorus on AUX B */
    {
        snd::ReverbParam r;   /* defaults = the game's values */
        snd::ChorusParam c;
        snd::setReverb(&r);
        snd::setChorus(&c);
        snd::setBusEffect(0, getenv("SND_NO_FX") ? 0 : 1);
        snd::setBusEffect(1, getenv("SND_NO_FX") ? 0 : 2);
    }
    FILE* f = fopen(argv[2], "wb");
    if (!f) return 1;
    std::vector<int16_t> pcm;
    float buf[snd::kFrame * 2];
    auto render = [&](int frames) {
        for (int i = 0; i < frames; i++) {
            snd::mixFrame(buf);
            for (float v : buf) {
                v = v > 1.0f ? 1.0f : (v < -1.0f ? -1.0f : v);
                pcm.push_back((int16_t)(v * 32767.0f));
            }
        }
    };
    const double framesPerGameFrame = (snd::kRate / 60.0) / snd::kFrame;   /* 5.55 */
    for (int a = 3; a < argc; a++) {
        std::string lab = argv[a];
        double secs = 8.0;
        size_t at = lab.find('@');
        if (at != std::string::npos) {
            secs = atof(lab.c_str() + at + 1);
            lab = lab.substr(0, at);
        }
        uint32_t id = snd::archive()->soundId(lab.c_str());
        if (id == 0xFFFFFFFFu) id = (uint32_t)strtoul(lab.c_str(), nullptr, 0);
        snd::Sound* s = snd::prepare(id, nullptr, nullptr);
        if (!s) {
            fprintf(stderr, "%s: cannot prepare\n", lab.c_str());
            continue;
        }
        if (const char* fx = getenv("SND_FX_SEND")) {   /* test: send to reverb (A) and chorus (B) */
            snd::setFxSend(s, 0, (float)atof(fx));
            snd::setFxSend(s, 1, (float)atof(fx));
        }
        snd::start(s);
        gDone = false;
        double acc = 0;
        int gameFrames = 0, stopAt = (int)(secs * 60);
        bool stopping = false;
        while (!gDone && gameFrames < stopAt + 120) {
            snd::update(onFinished, nullptr);
            if (gDone) break;
            if (gameFrames == stopAt && !stopping) {
                snd::stop(s, 60);
                stopping = true;
            }
            acc += framesPerGameFrame;
            int n = (int)acc;
            acc -= n;
            render(n);
            gameFrames++;
        }
        render(64);   /* release tails */
        fprintf(stderr, "%s (id %u, type %d): %.2f s%s\n", lab.c_str(), id, snd::archive()->sounds[id].type,
                gameFrames / 60.0, gDone && !stopping ? " (ended by itself)" : "");
    }
    uint32_t bytes = (uint32_t)(pcm.size() * 2);
    auto w32 = [&](uint32_t v) { fwrite(&v, 4, 1, f); };
    auto w16 = [&](uint16_t v) { fwrite(&v, 2, 1, f); };
    fwrite("RIFF", 1, 4, f); w32(36 + bytes); fwrite("WAVEfmt ", 1, 8, f);
    w32(16); w16(1); w16(2); w32(snd::kRate); w32(snd::kRate * 4); w16(4); w16(16);
    fwrite("data", 1, 4, f); w32(bytes);
    fwrite(pcm.data(), 2, pcm.size(), f);
    fclose(f);
    double peak = 0;
    for (int16_t v : pcm) peak = std::max(peak, (double)abs(v));
    fprintf(stderr, "wrote %s: %.2f s, peak %.3f\n", argv[2], pcm.size() / 2.0 / snd::kRate, peak / 32767.0);
    return 0;
}
