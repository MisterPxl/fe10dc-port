/* Host sound engine output: the mixer thread (one 3 ms frame of 96 samples at a time, like
   the Wii's AX frame), the AI DMA path of the movie player, and the device.

   Device: CoreAudio output unit (macOS default output, iOS RemoteIO), float stereo at
   32 kHz; CoreAudio converts to the device rate. The render callback only reads a ring
   buffer; the mixer thread keeps it filled ~40 ms ahead.

   Environment:
     FE10_SND_OUT=null     no device; frames are produced in real time anyway
     FE10_SND_WAV=path     also write everything that is played to a 32 kHz stereo WAV
     FE10_SND_VOLUME=x     override settings.ini [audio] volume and mute (1.0 = 100%)
     FE10_NO_SOUND=1       no mixer thread at all */
#include "snd_engine.h"
#include "fe10/mods.h"

#include <algorithm>

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#include <vector>
#include <string>
#include <mutex>
#include <algorithm>

#if defined(__APPLE__)
#include <AudioToolbox/AudioToolbox.h>
#include <TargetConditionals.h>
#elif defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmreg.h>
#include <mmsystem.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <condition_variable>
#elif defined(__linux__)
/* Linux (docs/port/LINUX.md): SDL3 audio stream (PipeWire, PulseAudio, ALSA, ...). SDL converts
   the 32 kHz float stereo to the device format; its callback only reads the ring. */
#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_error.h>
#endif

#include "fe10/host.h"

extern "C" int fe10_os_fast(void);                 /* os_rvl.cpp */
extern "C" uint64_t fe10_os_console_ns(void);

namespace {
/* single-producer single-consumer ring of interleaved stereo floats */
constexpr size_t kRingFrames = 32000 / 2;   /* 0.5 s */
float gRing[kRingFrames * 2];
std::atomic<size_t> gWr{0}, gRd{0};
size_t ringFill() { return gWr.load(std::memory_order_acquire) - gRd.load(std::memory_order_acquire); }

std::atomic<bool> gStarted{false};
std::atomic<bool> gFastMute{false};
std::atomic<float> gMaster{1.0f};
FILE* gWav = nullptr;
uint32_t gWavBytes = 0;
std::atomic<bool> gDevice{false};   /* false: no device (yet, or lost: Windows), the mixer keeps real time */

/* AI DMA (AIInitDMA / AIStartDMA / AIRegisterDMACallback): the movie player's audio.
   On the Wii the AI plays one DMA block after the other; when a block starts it raises the
   DMA interrupt, whose callback (rI thpAudioDmaCallback) registers the next block with AIInitDMA and
   fills it (MixAudio movieAudioMixSamples, 0x180 bytes = 96 stereo samples = 3 ms).
   Here the callback runs as a posted interrupt (fe10_irq_post), i.e. at the running game
   thread's next poll point, a few ms later. The mixer therefore never waits for it: every
   completed callback appends the block it just filled to a FIFO (aiIrq), the mixer takes 96
   samples per frame from the FIFO and posts as many callbacks as keep gAiAhead blocks queued or
   in flight. gAiAhead adapts: it starts at 8 blocks (24 ms of extra audio latency), grows by 8
   (up to 64) after each underrun (callbacks late: busy game threads in host code, a loaded Mac)
   and shrinks by 2 after 6 s without one. Several posted callbacks run back to back in one
   delivery and each one's block is copied right after it returns, so blocks are never lost,
   doubled or reordered.
   (Before 2026-11-23 the mixer read the DMA block only when a callback had finished within the
   same 3 ms frame and posted a new callback every frame: ~75 % of the 3 ms frames were silent,
   blocks were skipped and the movie's audio came out as chopped noise.) */
std::atomic<uintptr_t> gAiBuf{0};
std::atomic<uint32_t> gAiLen{0};
std::atomic<bool> gAiOn{false};
std::atomic<void (*)(void)> gAiCb{nullptr};

constexpr size_t kAiCap = 32768;       /* FIFO capacity in stereo samples (~1 s) */
constexpr int kAiAheadMin = 8, kAiAheadMax = 64;
int gAiAhead = kAiAheadMin;            /* blocks kept queued or in flight (guarded by gAiMx) */
int gAiCalm = 0;                       /* frames since the last underrun */
bool gAiPrimed = false;                /* the FIFO had data since AI start (no underrun before) */
std::mutex gAiMx;
int16_t gAiFifo[kAiCap * 2];           /* interleaved left, right */
size_t gAiRd = 0, gAiWr = 0;           /* sample counters (guarded by gAiMx) */
int gAiInFlight = 0;                   /* callbacks posted, not yet completed */
uint32_t gAiGen = 0;                   /* bumped on stop: stale callbacks don't enqueue */
/* FE10_TRACE_AI=1: once a second, blocks filled by the game, underrun samples, FIFO fill,
   lookahead, longest post -> callback delay */
int gAiTrace = -1;
uint64_t gAiStatBlocks = 0, gAiStatUnder = 0, gAiStatFrames = 0, gAiStatEmpty = 0;
std::atomic<uint64_t> gAiPostNs{0}, gAiMaxLat{0};
uint64_t nowNs() { return (uint64_t)std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

void aiIrq(void* arg) {
    uint32_t gen = (uint32_t)(uintptr_t)arg;
    if (uint64_t t0 = gAiPostNs.exchange(0)) { uint64_t l = nowNs() - t0; if (l > gAiMaxLat) gAiMaxLat = l; }
    if (auto cb = gAiCb.load()) cb();
    std::lock_guard<std::mutex> g(gAiMx);
    if (gen != gAiGen) return;
    if (gAiInFlight > 0) gAiInFlight--;
    const uint8_t* p = (const uint8_t*)gAiBuf.load();
    uint32_t n = gAiLen.load() / 4;
    if (!p || !gAiOn.load()) return;
    if (gAiWr - gAiRd + n > kAiCap) return;   /* cannot happen with <= kAiAheadMax blocks */
    for (uint32_t i = 0; i < n; i++) {
        /* host-endian: the game's MixAudio (movieAudioMixSamples) writes the THP decoder's native s16
           samples into the DMA block. AI order is right, left (the SDK's THPAudioDecode puts
           the left channel at +1, as Dolphin's DMA mixer reads it) */
        int16_t l, r;
        memcpy(&r, p + 4 * i, 2);
        memcpy(&l, p + 4 * i + 2, 2);
        size_t k = (gAiWr + i) % kAiCap;
        gAiFifo[2 * k] = l;
        gAiFifo[2 * k + 1] = r;
    }
    gAiWr += n;
    gAiStatBlocks++;
    bool any = false;
    for (uint32_t i = 0; i < n * 4 && !any; i++) any = p[i] != 0;
    if (!any) gAiStatEmpty++;   /* the player had no decoded audio (MixAudio wrote silence) */
}

void mixAi(float* out) {
    void (*cb)(void) = gAiCb.load();
    int post = 0;
    uint32_t gen;
    {
        std::lock_guard<std::mutex> g(gAiMx);
        if (!gAiOn.load()) {
            gAiRd = gAiWr;
            return;
        }
        size_t have = gAiWr - gAiRd;
        size_t n = std::min<size_t>(have, snd::kFrame);   /* underrun: the rest stays silent */
        for (size_t i = 0; i < n; i++) {
            size_t k = (gAiRd + i) % kAiCap;
            out[2 * i] += gAiFifo[2 * k] / 32768.0f;
            out[2 * i + 1] += gAiFifo[2 * k + 1] / 32768.0f;
        }
        gAiRd += n;
        if (n) gAiPrimed = true;
        if (n < (size_t)snd::kFrame && gAiPrimed) {
            gAiAhead = std::min(gAiAhead + 8, kAiAheadMax);
            gAiCalm = 0;
        } else if (++gAiCalm >= 2000 && gAiAhead > kAiAheadMin) {
            gAiAhead = std::max(gAiAhead - 2, kAiAheadMin);
            gAiCalm = 0;
        }
        if (gAiTrace < 0) gAiTrace = getenv("FE10_TRACE_AI") ? 1 : 0;
        if (gAiTrace) {
            gAiStatUnder += snd::kFrame - n;
            if (++gAiStatFrames % (snd::kRate / snd::kFrame) == 0) {
                fprintf(stderr, "fe10-ai: blocks %llu empty %llu underrun %llu fifo %zu inflight %d ahead %d maxlat %.1f ms\n",
                        (unsigned long long)gAiStatBlocks, (unsigned long long)gAiStatEmpty, (unsigned long long)gAiStatUnder,
                        (size_t)(gAiWr - gAiRd), gAiInFlight, gAiAhead, gAiMaxLat.exchange(0) / 1e6);
                gAiStatBlocks = gAiStatUnder = gAiStatEmpty = 0;
            }
        }
        /* keep gAiAhead blocks queued or being filled */
        uint32_t blk = std::max<uint32_t>(gAiLen.load() / 4, 1);
        size_t queued = (gAiWr - gAiRd) / blk + (size_t)gAiInFlight;
        if (cb && queued < (size_t)gAiAhead) {
            post = gAiAhead - (int)queued;
            gAiInFlight += post;
        }
        gen = gAiGen;
    }
    if (post) { uint64_t z = 0; gAiPostNs.compare_exchange_strong(z, nowNs()); }
    for (int i = 0; i < post; i++) fe10_irq_post(aiIrq, (void*)(uintptr_t)gen);
}

void wavHeader(FILE* f, uint32_t bytes) {
    auto w32 = [&](uint32_t v) { fwrite(&v, 4, 1, f); };
    auto w16 = [&](uint16_t v) { fwrite(&v, 2, 1, f); };
    fseek(f, 0, SEEK_SET);
    fwrite("RIFF", 1, 4, f); w32(36 + bytes); fwrite("WAVEfmt ", 1, 8, f);
    w32(16); w16(1); w16(2); w32(snd::kRate); w32(snd::kRate * 4); w16(4); w16(16);
    fwrite("data", 1, 4, f); w32(bytes);
}

void produceFrame() {
    float buf[snd::kFrame * 2];
    {
        std::lock_guard<std::mutex> g(snd::lock());
        snd::mixFrame(buf);
    }
    mixAi(buf);
    const float master = gMaster.load(std::memory_order_relaxed);
    for (float& v : buf) {
        v *= master;
        v = v > 1.0f ? 1.0f : (v < -1.0f ? -1.0f : v);
    }
    if (gWav) {
        int16_t pcm[snd::kFrame * 2];
        for (int i = 0; i < snd::kFrame * 2; i++) pcm[i] = (int16_t)lrintf(buf[i] * 32767.0f);
        fwrite(pcm, 2, snd::kFrame * 2, gWav);
        gWavBytes += sizeof pcm;
        if ((gWavBytes & 0xFFFF) < sizeof pcm) {
            long pos = ftell(gWav);
            wavHeader(gWav, gWavBytes);
            fseek(gWav, pos, SEEK_SET);
            fflush(gWav);
        }
    }
    size_t w = gWr.load(std::memory_order_relaxed);
    for (int i = 0; i < snd::kFrame; i++) {
        size_t k = (w + i) % kRingFrames;
        gRing[2 * k] = buf[2 * i];
        gRing[2 * k + 1] = buf[2 * i + 1];
    }
    gWr.store(w + snd::kFrame, std::memory_order_release);
}

#if defined(__APPLE__)
AudioComponentInstance gUnit = nullptr;

OSStatus render(void*, AudioUnitRenderActionFlags*, const AudioTimeStamp*, UInt32, UInt32 frames, AudioBufferList* io) {
    float* out = (float*)io->mBuffers[0].mData;
    if (gFastMute.load()) {   /* fast forward: the mixer runs ahead in console time, play silence */
        memset(out, 0, (size_t)frames * 8);
        gRd.store(gWr.load(std::memory_order_acquire), std::memory_order_release);
        return noErr;
    }
    size_t have = ringFill();
    size_t r = gRd.load(std::memory_order_relaxed);
    for (UInt32 i = 0; i < frames; i++) {
        if (i < have) {
            size_t k = (r + i) % kRingFrames;
            out[2 * i] = gRing[2 * k];
            out[2 * i + 1] = gRing[2 * k + 1];
        } else {
            out[2 * i] = out[2 * i + 1] = 0.0f;
        }
    }
    gRd.store(r + std::min<size_t>(have, frames), std::memory_order_release);
    return noErr;
}

bool openDevice() {
    AudioComponentDescription d = {};
    d.componentType = kAudioUnitType_Output;
#if TARGET_OS_IPHONE
    d.componentSubType = kAudioUnitSubType_RemoteIO;
#else
    d.componentSubType = kAudioUnitSubType_DefaultOutput;
#endif
    d.componentManufacturer = kAudioUnitManufacturer_Apple;
    AudioComponent c = AudioComponentFindNext(nullptr, &d);
    if (!c || AudioComponentInstanceNew(c, &gUnit) != noErr) return false;
    AudioStreamBasicDescription f = {};
    f.mSampleRate = snd::kRate;
    f.mFormatID = kAudioFormatLinearPCM;
    f.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    f.mChannelsPerFrame = 2;
    f.mFramesPerPacket = 1;
    f.mBitsPerChannel = 32;
    f.mBytesPerFrame = 8;
    f.mBytesPerPacket = 8;
    if (AudioUnitSetProperty(gUnit, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0, &f, sizeof f) != noErr)
        return false;
    AURenderCallbackStruct cb = {render, nullptr};
    if (AudioUnitSetProperty(gUnit, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0, &cb, sizeof cb) != noErr)
        return false;
    if (AudioUnitInitialize(gUnit) != noErr) return false;
    if (AudioOutputUnitStart(gUnit) != noErr) return false;
    return true;
}
#endif
std::atomic<bool> gQuit{false};

#if defined(_WIN32)
const char* gWinBackend = "none";

void drainRingF32(float* out, uint32_t frames) {
    if (gFastMute.load()) {
        memset(out, 0, (size_t)frames * 8);
        gRd.store(gWr.load(std::memory_order_acquire), std::memory_order_release);
        return;
    }
    size_t have = ringFill();
    size_t r = gRd.load(std::memory_order_relaxed);
    for (uint32_t i = 0; i < frames; i++) {
        if (i < have) {
            size_t k = (r + i) % kRingFrames;
            out[2 * i] = gRing[2 * k];
            out[2 * i + 1] = gRing[2 * k + 1];
        } else {
            out[2 * i] = out[2 * i + 1] = 0.0f;
        }
    }
    gRd.store(r + std::min<size_t>(have, frames), std::memory_order_release);
}

void drainRingS16(int16_t* out, uint32_t frames) {
    if (gFastMute.load()) {
        memset(out, 0, (size_t)frames * 4);
        gRd.store(gWr.load(std::memory_order_acquire), std::memory_order_release);
        return;
    }
    size_t have = ringFill();
    size_t r = gRd.load(std::memory_order_relaxed);
    for (uint32_t i = 0; i < frames; i++) {
        if (i < have) {
            size_t k = (r + i) % kRingFrames;
            float l = gRing[2 * k], ri = gRing[2 * k + 1];
            if (l > 1.0f) l = 1.0f; else if (l < -1.0f) l = -1.0f;
            if (ri > 1.0f) ri = 1.0f; else if (ri < -1.0f) ri = -1.0f;
            out[2 * i] = (int16_t)lrintf(l * 32767.0f);
            out[2 * i + 1] = (int16_t)lrintf(ri * 32767.0f);
        } else {
            out[2 * i] = out[2 * i + 1] = 0;
        }
    }
    gRd.store(r + std::min<size_t>(have, frames), std::memory_order_release);
}

#ifndef AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM
#define AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM 0x80000000u
#endif
#ifndef AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY
#define AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY 0x08000000u
#endif

static const GUID kCLSID_MMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
static const GUID kIID_IMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
static const GUID kIID_IAudioClient = {
    0x1CB9AD4C, 0xDBFA, 0x4C32, {0xB1, 0x78, 0xC2, 0xF5, 0x68, 0xA7, 0x03, 0xB2}};
static const GUID kIID_IAudioRenderClient = {
    0xF294ACFC, 0x3146, 0x4483, {0xA7, 0xBF, 0xAD, 0xDC, 0xA7, 0xC2, 0x60, 0xE2}};

bool openWasapi() {
    HMODULE ole = LoadLibraryA("ole32.dll");
    if (!ole) return false;
    using CoInitExFn = HRESULT(WINAPI*)(LPVOID, DWORD);
    using CoCreateFn = HRESULT(WINAPI*)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID*);
    using CoUninitFn = void(WINAPI*)(void);
    auto pCoInitEx = (CoInitExFn)GetProcAddress(ole, "CoInitializeEx");
    auto pCoCreate = (CoCreateFn)GetProcAddress(ole, "CoCreateInstance");
    auto pCoUninit = (CoUninitFn)GetProcAddress(ole, "CoUninitialize");
    using CoFreeFn = void(WINAPI*)(LPVOID);
    auto pCoFree = (CoFreeFn)GetProcAddress(ole, "CoTaskMemFree");
    if (!pCoInitEx || !pCoCreate || !pCoUninit || !pCoFree) return false;

    std::mutex mu;
    std::condition_variable cv;
    bool ready = false;
    bool ok = false;

    std::thread([pCoInitEx, pCoCreate, pCoUninit, pCoFree, &mu, &cv, &ready, &ok]() {
        HRESULT hrCo = pCoInitEx(nullptr, COINIT_MULTITHREADED);
        bool didCo = SUCCEEDED(hrCo);
        IMMDeviceEnumerator* en = nullptr;
        IMMDevice* dev = nullptr;
        IAudioClient* client = nullptr;
        IAudioRenderClient* rc = nullptr;
        HANDLE ev = nullptr;
        UINT32 bufFrames = 0;
        bool useEvent = false;

        auto closeClient = [&]() {
            if (client) client->Stop();
            if (rc) rc->Release();
            if (client) client->Release();
            if (dev) dev->Release();
            if (en) en->Release();
            if (ev) CloseHandle(ev);
            rc = nullptr;
            client = nullptr;
            dev = nullptr;
            en = nullptr;
            ev = nullptr;
            bufFrames = 0;
            useEvent = false;
        };
        auto cleanup = [&]() {
            closeClient();
            if (didCo) pCoUninit();
        };

        /* the default device, started */
        auto openClient = [&]() -> bool {
        HRESULT hr = pCoCreate(kCLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL, kIID_IMMDeviceEnumerator, (void**)&en);
        if (SUCCEEDED(hr) && en) hr = en->GetDefaultAudioEndpoint(eRender, eConsole, &dev);
        if (SUCCEEDED(hr) && dev) hr = dev->Activate(kIID_IAudioClient, CLSCTX_ALL, nullptr, (void**)&client);
        if (SUCCEEDED(hr) && client) {
            WAVEFORMATEX fmt{};
            fmt.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
            fmt.nChannels = 2;
            fmt.nSamplesPerSec = snd::kRate;
            fmt.wBitsPerSample = 32;
            fmt.nBlockAlign = fmt.nChannels * (fmt.wBitsPerSample / 8);
            fmt.nAvgBytesPerSec = fmt.nSamplesPerSec * fmt.nBlockAlign;
            fmt.cbSize = 0;

            REFERENCE_TIME dur = 400000; /* 40 ms in 100 ns units */
            DWORD flags = AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM | AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY;
            ev = CreateEventA(nullptr, FALSE, FALSE, nullptr);
            if (ev) {
                hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED, flags | AUDCLNT_STREAMFLAGS_EVENTCALLBACK, dur, 0, &fmt, nullptr);
                if (SUCCEEDED(hr) && SUCCEEDED(client->SetEventHandle(ev))) {
                    useEvent = true;
                } else {
                    /* fall back to polling mode on drivers that dislike event+autoconvert */
                    client->Release();
                    client = nullptr;
                    if (SUCCEEDED(dev->Activate(kIID_IAudioClient, CLSCTX_ALL, nullptr, (void**)&client)) && client) {
                        hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED, flags, dur, 0, &fmt, nullptr);
                    } else {
                        hr = E_FAIL;
                    }
                }
            } else {
                hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED, flags, dur, 0, &fmt, nullptr);
            }
            if (SUCCEEDED(hr)) hr = client->GetBufferSize(&bufFrames);
            if (SUCCEEDED(hr)) hr = client->GetService(kIID_IAudioRenderClient, (void**)&rc);
            if (SUCCEEDED(hr) && rc && bufFrames > 0) {
                BYTE* dst = nullptr;
                if (SUCCEEDED(rc->GetBuffer(bufFrames, &dst)) && dst) {
                    memset(dst, 0, (size_t)bufFrames * 8);
                    rc->ReleaseBuffer(bufFrames, 0);
                }
                hr = client->Start();
            }
        }

        return SUCCEEDED(hr) && client && rc && bufFrames > 0;
        };

        bool started = openClient();
        {
            std::lock_guard<std::mutex> lk(mu);
            ok = started;
            ready = true;
        }
        cv.notify_one();

        if (!started) {
            cleanup();
            return;
        }

        /* another default device was chosen in Windows while `dev` still works: asked once a second */
        ULONGLONG checked = GetTickCount64();
        auto defaultChanged = [&]() {
            if (GetTickCount64() - checked < 1000) return false;
            checked = GetTickCount64();
            IMMDevice* now = nullptr;
            LPWSTR a = nullptr, b = nullptr;
            bool other = SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &now)) && now && SUCCEEDED(now->GetId(&a)) &&
                         SUCCEEDED(dev->GetId(&b)) && a && b && wcscmp(a, b) != 0;
            if (a) pCoFree(a);
            if (b) pCoFree(b);
            if (now) now->Release();
            return other;
        };

        while (!gQuit.load()) {
            if (useEvent && ev) {
                WaitForSingleObject(ev, 20);
            } else {
                Sleep(4);
            }
            if (gQuit.load()) break;
            UINT32 pad = 0;
            const bool lost = FAILED(client->GetCurrentPadding(&pad));
            if (lost || defaultChanged()) {
                /* the device is gone (headphones off, monitor off, other format). Without a device the mixer keeps
                   real time by itself, so movies go on; the new default device is opened as soon as there is one */
                gDevice.store(false);
                closeClient();
                fprintf(stderr, lost ? "fe10-snd: sound device lost\n" : "fe10-snd: another default sound device\n");
                for (bool wait = lost; !gQuit.load(); wait = true) {
                    for (int i = 0; wait && i < 25 && !gQuit.load(); i++) Sleep(20);
                    if (gQuit.load() || openClient()) break;
                    closeClient();
                }
                if (gQuit.load()) break;
                gDevice.store(true);
                fprintf(stderr, "fe10-snd: sound device open again\n");
                continue;
            }
            UINT32 avail = bufFrames > pad ? bufFrames - pad : 0;
            if (avail == 0) continue;
            BYTE* dst = nullptr;
            if (SUCCEEDED(rc->GetBuffer(avail, &dst)) && dst) {
                drainRingF32((float*)dst, avail);
                rc->ReleaseBuffer(avail, 0);
            }
        }
        cleanup();
    }).detach();

    std::unique_lock<std::mutex> lk(mu);
    cv.wait(lk, [&]() { return ready; });
    if (ok) gWinBackend = "WASAPI 32 kHz";
    return ok;
}

bool openWaveOut() {
    HMODULE winmm = LoadLibraryA("winmm.dll");
    if (!winmm) return false;
    using OpenFn = MMRESULT(WINAPI*)(LPHWAVEOUT, UINT, LPCWAVEFORMATEX, DWORD_PTR, DWORD_PTR, DWORD);
    using PrepFn = MMRESULT(WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
    using WriteFn = MMRESULT(WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
    using UnprepFn = MMRESULT(WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
    using ResetFn = MMRESULT(WINAPI*)(HWAVEOUT);
    using CloseFn = MMRESULT(WINAPI*)(HWAVEOUT);
    auto pOpen = (OpenFn)GetProcAddress(winmm, "waveOutOpen");
    auto pPrep = (PrepFn)GetProcAddress(winmm, "waveOutPrepareHeader");
    auto pWrite = (WriteFn)GetProcAddress(winmm, "waveOutWrite");
    auto pUnprep = (UnprepFn)GetProcAddress(winmm, "waveOutUnprepareHeader");
    auto pReset = (ResetFn)GetProcAddress(winmm, "waveOutReset");
    auto pClose = (CloseFn)GetProcAddress(winmm, "waveOutClose");
    if (!pOpen || !pPrep || !pWrite || !pUnprep || !pReset || !pClose) return false;

    HANDLE ev = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (!ev) return false;
    WAVEFORMATEX fmt{};
    fmt.wFormatTag = WAVE_FORMAT_PCM;
    fmt.nChannels = 2;
    fmt.nSamplesPerSec = snd::kRate;
    fmt.wBitsPerSample = 16;
    fmt.nBlockAlign = 4;
    fmt.nAvgBytesPerSec = snd::kRate * 4;
    HWAVEOUT hwo = nullptr;
    if (pOpen(&hwo, WAVE_MAPPER, &fmt, (DWORD_PTR)ev, 0, CALLBACK_EVENT) != MMSYSERR_NOERROR || !hwo) {
        CloseHandle(ev);
        return false;
    }

    std::thread([hwo, ev, pPrep, pWrite, pUnprep, pReset, pClose]() {
        constexpr int kNumBufs = 4;
        constexpr uint32_t kBufFrames = 320; /* 10 ms at 32 kHz */
        std::vector<int16_t> pcm(kNumBufs * kBufFrames * 2, 0);
        WAVEHDR hdrs[kNumBufs]{};
        for (int i = 0; i < kNumBufs; i++) {
            hdrs[i].lpData = (LPSTR)&pcm[(size_t)i * kBufFrames * 2];
            hdrs[i].dwBufferLength = kBufFrames * 4;
            pPrep(hwo, &hdrs[i], sizeof(WAVEHDR));
            pWrite(hwo, &hdrs[i], sizeof(WAVEHDR));
        }
        while (!gQuit.load()) {
            WaitForSingleObject(ev, 20);
            if (gQuit.load()) break;
            for (int i = 0; i < kNumBufs; i++) {
                if (hdrs[i].dwFlags & WHDR_DONE) {
                    drainRingS16(&pcm[(size_t)i * kBufFrames * 2], kBufFrames);
                    pWrite(hwo, &hdrs[i], sizeof(WAVEHDR));
                }
            }
        }
        pReset(hwo);
        for (int i = 0; i < kNumBufs; i++) pUnprep(hwo, &hdrs[i], sizeof(WAVEHDR));
        pClose(hwo);
        CloseHandle(ev);
    }).detach();

    gWinBackend = "waveOut 32 kHz";
    return true;
}

bool openDevice() {
    if (openWasapi()) return true;
    return openWaveOut();
}
#elif defined(__linux__)
SDL_AudioStream* gStream = nullptr;
std::string gSdlDriver;
void SDLCALL sdlFeed(void*, SDL_AudioStream* st, int additional, int) {
    if (additional <= 0) return;
    uint32_t frames = (uint32_t)additional / 8;
    static thread_local std::vector<float> out;
    out.resize((size_t)frames * 2);
    if (gFastMute.load()) {   /* fast forward: the mixer runs ahead in console time, play silence */
        std::fill(out.begin(), out.end(), 0.0f);
        gRd.store(gWr.load(std::memory_order_acquire), std::memory_order_release);
    } else {
        size_t have = ringFill();
        size_t r = gRd.load(std::memory_order_relaxed);
        for (uint32_t i = 0; i < frames; i++) {
            if (i < have) {
                size_t k = (r + i) % kRingFrames;
                out[2 * i] = gRing[2 * k];
                out[2 * i + 1] = gRing[2 * k + 1];
            } else {
                out[2 * i] = out[2 * i + 1] = 0.0f;
            }
        }
        gRd.store(r + std::min<size_t>(have, frames), std::memory_order_release);
    }
    SDL_PutAudioStreamData(st, out.data(), (int)(frames * 8));
}
bool openDevice() {
    /* a small device buffer: the ring is kept 40 ms ahead, the default would add ~20-40 ms more */
    SDL_SetHint("SDL_AUDIO_DEVICE_SAMPLE_FRAMES", "512");
    if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        fprintf(stderr, "fe10-snd: SDL audio init failed: %s\n", SDL_GetError());
        return false;
    }
    SDL_AudioSpec spec = {SDL_AUDIO_F32, 2, (int)snd::kRate};
    gStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, sdlFeed, nullptr);
    if (!gStream) {
        fprintf(stderr, "fe10-snd: no audio device: %s\n", SDL_GetError());
        return false;
    }
    SDL_ResumeAudioStreamDevice(gStream);
    const char* d = SDL_GetCurrentAudioDriver();
    gSdlDriver = d ? d : "?";
    return true;
}
#elif !defined(__APPLE__)
bool openDevice() { return false; }
#endif

void onExit() {
    gQuit.store(true);
#if defined(__APPLE__)
    if (gUnit) AudioOutputUnitStop(gUnit);
#elif defined(__linux__)
    if (gStream) SDL_PauseAudioStreamDevice(gStream);
#endif
    std::this_thread::sleep_for(std::chrono::milliseconds(20));   /* let a running frame finish */
    if (gWav) {
        wavHeader(gWav, gWavBytes);
        fclose(gWav);
        gWav = nullptr;
    }
}

void mixerThread() {
    using clk = std::chrono::steady_clock;
    const size_t target = snd::kRate * 40 / 1000;   /* 40 ms ahead of the device */
    auto t0 = clk::now();
    uint64_t produced = 0;
    bool hadDevice = gDevice.load();
    uint64_t fastNs = 0, fastDone = 0;   /* fast forward: console ns at the start, frames since */
    while (!gQuit.load()) {
        /* fast forward (os_rvl.cpp): the game runs faster than real time, so the sound engine is
           paced by the console clock instead of the device or the host clock (voices, streams
           and THP audio callbacks stay in step with the game); the output is muted */
        if (fe10_os_fast()) {
            uint64_t ns = fe10_os_console_ns();
            if (!gFastMute.load()) {
                gFastMute.store(true);
                fastNs = ns;
                fastDone = 0;
            }
            uint64_t due = (ns - fastNs) / 1000 * snd::kRate / 1000000;
            for (int i = 0; i < 64 && fastDone + snd::kFrame <= due; i++) {   /* <= 64 frames per pass */
                produceFrame();
                fastDone += snd::kFrame;
            }
            if (!gDevice) gRd.store(gWr.load());
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            continue;
        }
        if (gFastMute.exchange(false)) {   /* back to normal: restart the real-time pacing */
            t0 = clk::now();
            produced = 0;
            gRd.store(gWr.load());
        }
        const bool dev = gDevice.load();
        if (dev != hadDevice) {   /* device lost or back: restart the real-time pacing */
            hadDevice = dev;
            t0 = clk::now();
            produced = 0;
            gRd.store(gWr.load());
        }
        if (dev) {
            while (ringFill() < target) produceFrame();
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        } else {
            /* no device: real-time pace, the ring is drained here */
            uint64_t due = (uint64_t)std::chrono::duration_cast<std::chrono::microseconds>(clk::now() - t0).count() *
                           snd::kRate / 1000000;
            while (produced + snd::kFrame <= due) {
                produceFrame();
                produced += snd::kFrame;
                gRd.store(gWr.load());
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(3));
        }
    }
}
}  // namespace

extern "C" {
void fe10_snd_output_apply_settings(void) {
    float master;
    if (const char* v = getenv("FE10_SND_VOLUME")) master = (float)atof(v);
    else if (fe10_setting_bool("audio.mute", 0)) master = 0.f;
    else master = std::clamp(fe10_setting_int("audio.volume", 100), 0, 100) / 100.f;
    gMaster.store(master, std::memory_order_relaxed);
}

void fe10_snd_output_start(void) {
    if (gStarted.exchange(true)) return;
    if (getenv("FE10_NO_SOUND")) return;
    fe10_snd_output_apply_settings();
    if (const char* w = getenv("FE10_SND_WAV")) {
        gWav = fopen(w, "wb");
        if (gWav) wavHeader(gWav, 0);
    }
    const char* o = getenv("FE10_SND_OUT");
    gDevice = !(o && strcmp(o, "null") == 0) && openDevice();
    atexit(onExit);
#if defined(__APPLE__)
    fprintf(stderr, "fe10-snd: output %s%s\n", gDevice ? "CoreAudio 32 kHz" : "none (real-time null)",
            gWav ? ", WAV copy" : "");
#elif defined(_WIN32)
    fprintf(stderr, "fe10-snd: output %s%s\n", gDevice ? gWinBackend : "none (real-time null)",
            gWav ? ", WAV copy" : "");
#elif defined(__linux__)
    fprintf(stderr, "fe10-snd: output %s%s%s\n", gDevice ? "SDL3 32 kHz via " : "none (real-time null)",
            gDevice ? gSdlDriver.c_str() : "", gWav ? ", WAV copy" : "");
#else
    fprintf(stderr, "fe10-snd: output %s%s\n", gDevice ? "device 32 kHz" : "none (real-time null)",
            gWav ? ", WAV copy" : "");
#endif
    std::thread(mixerThread).detach();
}

/* window closed / Cmd+Q (os_rvl.cpp): stop the device and finish the WAV copy before _exit */
void fe10_snd_output_stop(void) {
    static std::atomic<bool> done{false};
    if (gStarted.load() && !done.exchange(true)) onExit();
}

void fe10_snd_ai_set(uint32_t, uint32_t) {}

void fe10_snd_ai_start(int on) {
    std::lock_guard<std::mutex> g(gAiMx);
    bool was = gAiOn.exchange(on != 0);
    if (was && !on) {   /* stopped: drop what is queued, callbacks still pending are stale */
        gAiRd = gAiWr;
        gAiInFlight = 0;
        gAiGen++;
        gAiPrimed = false;
    }
}
void fe10_snd_ai_callback(void (*cb)(void)) { gAiCb.store(cb); }

/* used by snd_nw4r.cpp (host pointer form): the next block; the callback that set it fills it */
void fe10_snd_ai_dma(const void* p, uint32_t len) {
    gAiBuf.store((uintptr_t)p);
    gAiLen.store(len);
}
}
