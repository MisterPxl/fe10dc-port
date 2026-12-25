/* Host sound engine (P4 audio, docs/port/P4_SOUND.md).

   Replaces nw4r::snd + AX + AI of the Wii build with a host engine: the game keeps calling
   the nw4r entry points (snd_nw4r.cpp forwards them here); this engine reads the sound
   archive (RSAR 1.4) and the streams (RSTM) itself, runs the sequence (RSEQ/RBNK), wave
   sound (RWSD) and stream players, mixes at the Wii DSP rate (32 kHz, 3 ms frames) and
   hands the result to snd_output.cpp (CoreAudio, or a WAV file / nothing).

   Behaviour follows the decompiled FE10 nw4r::snd (lib/ogws/src/nw4r/snd): MML parser,
   envelope/LFO/sweep, volume and pan formulas, fade frames counted in game frames
   (SoundArchivePlayer::Update), sequence ticks every 3 ms.

   Threads: game threads call the API (snd_nw4r.cpp), the mixer thread calls
   snd_mix_frame(); one mutex (snd_lock) protects all engine state. */
#ifndef FE10_SND_ENGINE_H
#define FE10_SND_ENGINE_H
#include <memory>
#include <cstdint>
#include <cstddef>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace snd {

constexpr int kRate = 32000;        /* mixer rate = Wii DSP rate */
constexpr int kFrame = 96;          /* samples per 3 ms frame */

/* ------------------------------------------------------------------ archive */
struct WaveRef {                    /* a DSP-ADPCM / PCM wave inside a byte buffer */
    const uint8_t* info = nullptr;  /* WaveInfo (big-endian) */
    const uint8_t* pool = nullptr;  /* base the WaveInfo data offsets are relative to */
};

struct WaveData {                   /* decoded WaveInfo, ready for a voice */
    int format = 2;                 /* 0 PCM8, 1 PCM16, 2 ADPCM */
    bool loop = false;
    int channels = 1;
    int rate = kRate;
    uint32_t loopStart = 0;         /* in samples */
    uint32_t end = 0;               /* number of samples (loop end + 1) */
    struct Ch {
        const uint8_t* data = nullptr;
        int16_t coef[16] = {};
        uint16_t ps = 0, loopPs = 0;
        int16_t yn1 = 0, yn2 = 0, loopYn1 = 0, loopYn2 = 0;
    } ch[2];
};

enum SoundType { kSeq = 1, kStrm = 2, kWave = 3 };

struct SoundInfo {
    std::string name;
    uint32_t fileId = 0;
    uint32_t playerId = 0;
    int volume = 127;
    int playerPriority = 64;
    int type = 0;
    int panMode = 0, panCurve = 0;
    /* 3D */
    uint32_t s3dFlags = 0;
    int decayCurve = 1, decayRatio = 128, doppler = 0;
    bool has3d = false;
    /* type-specific */
    uint32_t seqOffset = 0, bankId = 0, allocTrack = 0;
    int channelPriority = 64;
    bool releasePriorityFix = false;
    uint32_t strmStart = 0;
    int waveIndex = 0;
};

struct Archive {
    const uint8_t* raw = nullptr;    /* the whole .brsar, memory-mapped */
    std::shared_ptr<uint8_t> bytes;  /* or its bytes from a disc image */
    size_t size = 0;
    std::shared_ptr<const std::vector<uint8_t>> held;   /* set when raw is a VFS buffer */
    std::string path;                /* disc path of the .brsar */
    std::string dir;                 /* disc directory for external files (streams), with '/' */
    uint32_t hdr[10] = {};           /* RSAR header words 0x00..0x27 (native) */
    std::vector<SoundInfo> sounds;
    std::vector<uint32_t> bankFile;  /* bank id -> file id */
    std::vector<std::string> groupNames;
    struct Player { int maxSounds = 1; std::string name; };
    std::vector<Player> players;
    struct File { uint32_t size = 0, waveSize = 0; std::string extPath;
                  int32_t group = -1; uint32_t index = 0; };
    std::vector<File> files;
    struct Group { uint32_t offset = 0, size = 0, waveOffset = 0, waveSize = 0;
                   struct Item { uint32_t fileId, offset, size, waveOffset, waveSize; };
                   std::vector<Item> items; };
    std::vector<Group> groups;
    std::vector<std::pair<std::string, uint32_t>> soundIndex, groupIndex;   /* sorted */

    bool open(const std::string& discPath);
    uint32_t soundId(const char* label) const;
    uint32_t groupId(const char* label) const;
    /* internal file bytes and its wave pool (null if external / missing) */
    bool file(uint32_t fileId, const uint8_t** data, const uint8_t** wave) const;
};

/* a file of the game: memory-mapped, read into memory when gSource has it (a disc image), or a
   buffer of the virtual file system */
struct MappedFile {
    const uint8_t* p = nullptr;
    size_t n = 0;
    std::shared_ptr<uint8_t> own;   /* the bytes when they are not mapped */
    bool map(const std::string& path, bool stream = false);   /* stream: the first part now, the rest on a thread */
    std::shared_ptr<const std::vector<uint8_t>> held;   /* buffer overlay: p points into it */
    /* a disc path through fe10::vfs: buffer, else mod file, else the disc's file */
    bool mapDisc(const std::string& discPath, bool stream = false);
    void unmap();
};
/* where game files that are no host files come from (snd_nw4r.cpp: the disc image) */
struct Source {
    bool (*find)(const std::string& path, uint32_t* entry, uint32_t* length) = nullptr;
    int64_t (*read)(uint32_t entry, void* dst, size_t len, uint64_t off) = nullptr;
};
extern Source gSource;

bool readWaveInfo(const uint8_t* info, const uint8_t* pool, WaveData* out);

/* ------------------------------------------------------------------ API used by snd_nw4r */
struct Sound;   /* engine object behind one nw4r BasicSound */

std::mutex& lock();
bool init(const char* brsarDiscPath);
Archive* archive();
/* create a sound; returns null when the id is invalid or the player refused it */
Sound* prepare(uint32_t soundId, const float* actorPos /* or null */, void* actor);
void start(Sound*);
void stop(Sound*, int frames);
void pause(Sound*, bool on, int frames);
void fadeIn(Sound*, int frames);
bool isPaused(Sound*);
void setVolume(Sound*, float v, int frames);
void setPitch(Sound*, float v);
void setPan(Sound*, float v);
void setSurroundPan(Sound*, float v);
void setLpf(Sound*, float v);
void setMainSend(Sound*, float v);
void setFxSend(Sound*, int bus, float v);
void setTempoRatio(Sound*, float v);
void setChannelPriority(Sound*, int v);
bool readVariable(Sound*, int idx, int16_t* out);
bool writeVariable(Sound*, int idx, int16_t v);
bool readGlobalVariable(int idx, int16_t* out);
bool writeGlobalVariable(int idx, int16_t v);
int typeOf(Sound*);
void setPlayerVolume(int playerId, float v);
/* listener/actor (3D) */
void setListener(const float mtx[12]);
void setListenerParams(float interior, float maxVolDist, float unitDist);
void setActorPos(void* actor, const float pos[3]);
void actorGone(void* actor);
/* game-frame update: fades, 3D, finished sounds; finished(sound) is called (with the lock
   held) for every sound that has ended and is freed afterwards */
void update(void (*finished)(Sound*, void*), void* ctx);
/* ambient param (BasicSound +0x30, written by the game) and iteration over live sounds */
void setAmbient(Sound*, float vol, float pitch, float pan, float fx, float lpf);
/* aux effects: FxReverbHi / FxChorus parameter blocks (native), bus -> effect kind (0 none,
   1 reverb, 2 chorus) */
void setReverb(const void* reverbHiParam);
void setChorus(const void* chorusParam);
void setMono(bool on);
void setBusEffect(int bus, int kind);
void forEach(void (*fn)(Sound*, void*), void* ctx);
void* userData(Sound*);
void setUserData(Sound*, void*);
void stopAll();

/* ------------------------------------------------------------------ mixer side */
void mixFrame(float* out /* kFrame * 2 interleaved */);

}  // namespace snd

/* snd_output.cpp */
extern "C" {
void fe10_snd_output_start(void);
void fe10_snd_output_apply_settings(void);
/* AI DMA (THP movie audio): the game's buffer is mixed into the output */
void fe10_snd_ai_set(uint32_t wiiAddr, uint32_t len);
void fe10_snd_ai_start(int on);
void fe10_snd_ai_callback(void (*cb)(void));
}
#endif
