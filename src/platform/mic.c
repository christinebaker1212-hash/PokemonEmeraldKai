// Moemon Kai: the microphone, for CHATOT's CHATTER (include/mic.h). SDL's recording devices, opened only while the
// game listens: the pick (every device at once, the first spoken into wins) and a recording (the chosen device, or the
// PC's default). Devices are heard at 8000 samples a second; a recording waits for the voice (up to WAIT_SECONDS,
// the 100 ms before it kept) and keeps the second from there, made into Platinum's own kind of sound: 2000
// signed 8-bit samples (sound_chatot.c's CHATOT_CRY_SAMPLING_RATE). The DS's microphone was close and loud; a PC's is
// quiet (a normal voice peaks far below full scale) and Platinum's 4-bit saying kept nothing of it (the user,
// 2026-11-29: "HEAVILY distorted ... extremely low quality"): the second is filtered below 2000's own limit before it's
// thinned to 2000 a second (four averaged let the higher sounds fold down into it) and brought up to a DS's loudness.
// Tests: MOEMON_MIC_WAV=file.wav stands in for a microphone ("TEST MICROPHONE"), fed in as fast as a real one would be.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <SDL2/SDL.h>
#include "global.h"
#include "mic.h"

void MPNet_Log(const char *fmt, ...);

#define IN_RATE      8000
#define IN_SAMPLES   (MIC_RECORD_SAMPLES * (IN_RATE / MIC_RECORD_RATE))   // one second heard
#define WAIT_SECONDS 5                                                   // how long a recording waits for the voice
#define IN_MAX       (IN_RATE * WAIT_SECONDS + IN_SAMPLES)
#define ONSET_WIN    (IN_RATE / 100)                                     // the voice looked for 10 ms at a time
#define ONSET_LOUD   300                                                 // (its loudness at least this, -41 dBFS)
#define PRE_ROLL     (IN_RATE / 10)                                      // the 100 ms before the voice kept
#define LPF_TAPS     31                                                  // the filter before 8000 -> 2000
#define MAX_DEVICES  16
#define PICK_LOUD    3000                                                // a peak this loud picks the device
#define PICK_FRAMES  (60 * 15)                                           // the pick gives up after 15 seconds

static char sSelected[256];   // "" = the default device

struct Listener
{
    SDL_AudioDeviceID dev;
    char name[256];
    SDL_atomic_t peak;        // the loudest sample since the game last looked
};

static struct
{
    // the pick
    bool8 picking;
    u16 pickFrames;
    struct Listener pick[MAX_DEVICES];
    u8 pickCount;
    // a recording
    bool8 recording;
    SDL_AudioDeviceID dev;
    s16 in[IN_MAX];
    SDL_atomic_t have;        // samples heard so far
    int onset;                // where the kept second starts (-1: no voice yet)
    int scanned;              // samples looked through for the voice
    u32 noise;                // the quietest 10 ms heard so far (the room)
    int lastHave;             // (a device that stops sending: Mic_RecordingStalled)
    u32 lastGrowMs;
    SDL_atomic_t peak;
    u8 level;
    u32 startedMs;            // (SDL_GetTicks when the recording began)
    // the test file: 8000 samples a second
    bool8 testLoaded;
    s16 *test;
    u32 testLen, testPos;
} M;

// ---------------------------------------------------------------------------------------------------------------
// The test microphone (MOEMON_MIC_WAV)

static const char *TestPath(void)
{
    const char *p = getenv("MOEMON_MIC_WAV");
    return p != NULL && p[0] ? p : NULL;
}

static u32 LE32(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }
static u16 LE16(const u8 *p) { return p[0] | p[1] << 8; }

// The WAV as 8000 samples a second, one channel (8- or 16-bit PCM)
static void LoadTest(void)
{
    FILE *f;
    long n;
    u8 *d;
    u32 i = 12, rate = 0, bits = 0, ch = 0, dataOff = 0, dataLen = 0, frames;
    if (M.testLoaded || TestPath() == NULL)
        return;
    M.testLoaded = TRUE;
    f = fopen(TestPath(), "rb");
    if (f == NULL)
        return;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    d = n > 44 ? malloc(n) : NULL;
    if (d == NULL || fread(d, 1, n, f) != (size_t)n || memcmp(d, "RIFF", 4) != 0 || memcmp(d + 8, "WAVE", 4) != 0)
    {
        free(d);
        fclose(f);
        return;
    }
    fclose(f);
    while (i + 8 <= (u32)n)
    {
        u32 len = LE32(d + i + 4);
        if (memcmp(d + i, "fmt ", 4) == 0 && len >= 16)
            ch = LE16(d + i + 10), rate = LE32(d + i + 12), bits = LE16(d + i + 22);
        else if (memcmp(d + i, "data", 4) == 0)
            dataOff = i + 8, dataLen = len;
        i += 8 + len + (len & 1);
    }
    if (rate == 0 || ch == 0 || (bits != 8 && bits != 16) || dataOff == 0 || dataOff + dataLen > (u32)n)
    {
        free(d);
        return;
    }
    frames = dataLen / (ch * bits / 8);
    M.testLen = (u32)((u64)frames * IN_RATE / rate);
    M.test = malloc(sizeof(s16) * (M.testLen + 1));
    for (i = 0; M.test != NULL && i < M.testLen; i++)
    {
        u32 src = (u32)((u64)i * rate / IN_RATE);
        const u8 *s = d + dataOff + src * ch * (bits / 8);
        M.test[i] = bits == 16 ? (s16)LE16(s) : (s16)((s[0] - 128) << 8);
    }
    free(d);
}

static bool8 TestMode(void)
{
    LoadTest();
    return M.test != NULL;
}

// ---------------------------------------------------------------------------------------------------------------
// Devices

static bool8 AudioReady(void)
{
    static bool8 sTried;
    if (!(SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO) && !sTried)
    {
        // (the tests start the game without sound: the recording devices still want SDL's audio)
        sTried = TRUE;
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0)
            MPNet_Log("microphone: no audio (%s)", SDL_GetError());
    }
    return (SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO) != 0;
}

int Mic_Count(void)
{
    int n;
    if (TestMode())
        return 1;
    if (!AudioReady())
        return 0;
    n = SDL_GetNumAudioDevices(1);
    return n < 0 ? 0 : n > MAX_DEVICES ? MAX_DEVICES : n;
}

const char *Mic_Name(int i)
{
    const char *name;
    if (TestMode())
        return i == 0 ? "TEST MICROPHONE" : "";
    name = AudioReady() ? SDL_GetAudioDeviceName(i, 1) : NULL;
    return name != NULL ? name : "";
}

const char *Mic_SelectedName(void)
{
    return sSelected;
}

void Mic_SetSelected(const char *name)
{
    snprintf(sSelected, sizeof(sSelected), "%s", name != NULL ? name : "");
}

static int SelectedIndex(void)
{
    int i, n = Mic_Count();
    if (sSelected[0] == 0)
        return -1;
    for (i = 0; i < n; i++)
        if (strcmp(Mic_Name(i), sSelected) == 0)
            return i;
    return -2;   // (chosen, but not plugged in now)
}

void Mic_CycleSelected(int dir)
{
    int n = Mic_Count() + 1, cur = SelectedIndex() + 1;   // 0 = DEFAULT
    if (cur < 0)
        cur = 0;
    cur = ((cur + dir) % n + n) % n;
    Mic_SetSelected(cur == 0 ? "" : Mic_Name(cur - 1));
    MPNet_Log("microphone: %s", sSelected[0] ? sSelected : "the default");
}

bool8 Mic_IsAvailable(void)
{
    return Mic_Count() > 0 && SelectedIndex() != -2;
}

static SDL_AudioDeviceID Open(const char *name, SDL_AudioCallback cb, void *user)
{
    SDL_AudioSpec want, got;
    SDL_zero(want);
    want.freq = IN_RATE;
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 256;
    want.callback = cb;
    want.userdata = user;
    return SDL_OpenAudioDevice(name != NULL && name[0] ? name : NULL, 1, &want, &got, 0);
}

static int Peak(const s16 *s, int n)
{
    int i, p = 0;
    for (i = 0; i < n; i++)
        if (abs(s[i]) > p)
            p = abs(s[i]);
    return p;
}

// ---------------------------------------------------------------------------------------------------------------
// The pick: every device listened to at once

static void SDLCALL PickCallback(void *user, Uint8 *stream, int len)
{
    struct Listener *l = user;
    int p = Peak((const s16 *)stream, len / 2);
    if (p > SDL_AtomicGet(&l->peak))
        SDL_AtomicSet(&l->peak, p);
}

void Mic_StartPick(void)
{
    int i, n = Mic_Count();
    Mic_StopPick();
    M.picking = TRUE;
    M.pickFrames = 0;
    M.pickCount = 0;
    M.testPos = 0;
    if (TestMode())
    {
        MPNet_Log("microphone: listening to 1 device(s) for the one spoken into");
        return;
    }
    for (i = 0; i < n && M.pickCount < MAX_DEVICES; i++)
    {
        struct Listener *l = &M.pick[M.pickCount];
        snprintf(l->name, sizeof(l->name), "%s", Mic_Name(i));
        SDL_AtomicSet(&l->peak, 0);
        l->dev = Open(l->name, PickCallback, l);
        if (l->dev != 0)
        {
            SDL_PauseAudioDevice(l->dev, 0);
            M.pickCount++;
        }
    }
    MPNet_Log("microphone: listening to %d device(s) for the one spoken into", M.pickCount);
}

void Mic_StopPick(void)
{
    u8 i;
    for (i = 0; i < M.pickCount; i++)
        if (M.pick[i].dev != 0)
            SDL_CloseAudioDevice(M.pick[i].dev);
    M.pickCount = 0;
    M.picking = FALSE;
}

bool8 Mic_IsPicking(void)
{
    return M.picking;
}

static void PickUpdate(void)
{
    u8 i, best = 0xFF;
    int bestPeak = PICK_LOUD, loudest = 0;
    if (TestMode())
    {
        // the test file is the only device: its first loud stretch picks it
        u32 i2, end = M.testPos + IN_RATE / 60;
        for (i2 = M.testPos; i2 < end && i2 < M.testLen; i2++)
            if (abs(M.test[i2]) > loudest)
                loudest = abs(M.test[i2]);
        M.testPos = end;
        M.level = (u8)(loudest * 16 / 32768);
        if (loudest >= PICK_LOUD)
        {
            Mic_SetSelected("TEST MICROPHONE");
            MPNet_Log("microphone: picked %s", sSelected);
            Mic_StopPick();
        }
    }
    else
    {
        for (i = 0; i < M.pickCount; i++)
        {
            int p = SDL_AtomicSet(&M.pick[i].peak, 0);
            if (p > loudest)
                loudest = p;
            if (p >= bestPeak)
                bestPeak = p, best = i;
        }
        M.level = (u8)(loudest * 16 / 32768);
        if (best != 0xFF)
        {
            Mic_SetSelected(M.pick[best].name);
            MPNet_Log("microphone: picked %s", sSelected);
            Mic_StopPick();
            return;
        }
    }
    if (M.picking && ++M.pickFrames >= PICK_FRAMES)
    {
        MPNet_Log("microphone: nothing heard, the pick ends");
        Mic_StopPick();
    }
}

// ---------------------------------------------------------------------------------------------------------------
// A recording: the second from the voice on, from the chosen device

// (around the window's own middle: a line's steady offset isn't a voice)
static u32 WindowLoudness(const s16 *s, int n)
{
    int i;
    double mean = 0, sum = 0;
    for (i = 0; i < n; i++)
        mean += s[i];
    mean /= n;
    for (i = 0; i < n; i++)
        sum += (s[i] - mean) * (s[i] - mean);
    return (u32)sqrt(sum / n);
}

static int CompareFloat(const void *a, const void *b)
{
    float x = *(const float *)a, y = *(const float *)b;
    return x < y ? -1 : x > y;
}

static void SDLCALL RecordCallback(void *user, Uint8 *stream, int len)
{
    const s16 *s = (const s16 *)stream;
    int n = len / 2, have = SDL_AtomicGet(&M.have), take = IN_MAX - have, p;
    (void)user;
    if (take <= 0)
        return;
    if (take > n)
        take = n;
    memcpy(M.in + have, s, take * sizeof(s16));
    p = Peak(s, take);
    if (p > SDL_AtomicGet(&M.peak))
        SDL_AtomicSet(&M.peak, p);
    SDL_AtomicAdd(&M.have, take);
}

bool8 Mic_StartRecording(void)
{
    Mic_StopPick();
    Mic_StopRecording();
    SDL_AtomicSet(&M.have, 0);
    SDL_AtomicSet(&M.peak, 0);
    M.testPos = 0;
    M.onset = -1;
    M.scanned = 0;
    M.noise = 0;
    M.lastHave = 0;
    M.lastGrowMs = SDL_GetTicks();
    if (TestMode())
    {
        M.recording = TRUE;
        MPNet_Log("microphone: recording from %s", "TEST MICROPHONE");
        return TRUE;
    }
    if (!Mic_IsAvailable())
    {
        MPNet_Log("microphone: none to record from");
        return FALSE;
    }
    M.dev = Open(sSelected, RecordCallback, NULL);
    if (M.dev == 0 && sSelected[0])
        MPNet_Log("microphone: %s didn't open (%s)", sSelected, SDL_GetError());
    if (M.dev == 0)
        return FALSE;
    M.recording = TRUE;
    M.startedMs = M.lastGrowMs = SDL_GetTicks();
    SDL_PauseAudioDevice(M.dev, 0);
    MPNet_Log("microphone: recording from %s", sSelected[0] ? sSelected : "the default");
    return TRUE;
}

static void RecordUpdate(void)
{
    if (TestMode())
    {
        // as fast as a microphone hears it: a frame's worth of the file
        int have = SDL_AtomicGet(&M.have), take = IN_RATE / 60, i;
        if (take > IN_MAX - have)
            take = IN_MAX - have;
        for (i = 0; i < take; i++)
            M.in[have + i] = M.testPos + i < M.testLen ? M.test[M.testPos + i] : 0;
        SDL_AtomicSet(&M.peak, Peak(M.in + have, take));
        M.testPos += take;
        SDL_AtomicAdd(&M.have, take);
    }
    M.level = (u8)(SDL_AtomicSet(&M.peak, 0) * 16 / 32768);
    {
        int have = SDL_AtomicGet(&M.have);
        if (have != M.lastHave)
            M.lastHave = have, M.lastGrowMs = SDL_GetTicks();
        // the voice: the first 10 ms at least ONSET_LOUD and four times the quietest 10 ms heard before it (the
        // room), or four times ONSET_LOUD whatever came before (a voice from the very start)
        while (M.onset < 0 && M.scanned + ONSET_WIN <= have)
        {
            u32 rms = WindowLoudness(M.in + M.scanned, ONSET_WIN);
            if (rms >= ONSET_LOUD && ((M.scanned > 0 && rms >= M.noise * 4) || rms >= ONSET_LOUD * 4))
            {
                M.onset = M.scanned > PRE_ROLL ? M.scanned - PRE_ROLL : 0;
                MPNet_Log("microphone: the voice from %d ms", M.scanned * 1000 / IN_RATE);
            }
            if (M.scanned == 0 || rms < M.noise)
                M.noise = rms;
            M.scanned += ONSET_WIN;
        }
    }
}

// The second after the voice heard, or WAIT_SECONDS without one (Mic_TakeRecording then says so)
bool8 Mic_RecordingDone(void)
{
    int have = SDL_AtomicGet(&M.have);
    if (!M.recording)
        return FALSE;
    return M.onset >= 0 ? have >= M.onset + IN_SAMPLES : have >= IN_MAX;
}

// A device that stopped sending: three seconds without a sample (the test file is fed by frames: never)
bool8 Mic_RecordingStalled(void)
{
    return M.recording && !Mic_RecordingDone() && M.dev != 0 && SDL_GetTicks() - M.lastGrowMs > 3000;
}

// The kept second as Platinum's sound: the room's hum taken out, filtered below 1000 Hz (2000 a second's limit; a
// windowed sinc), every fourth kept, brought up so its loud part (the 99.5th of 100 by loudness) is 112 of 127
// (at most 64 times: a whisper isn't made a shout of the room), rounded, the last 20 ms faded out
bool8 Mic_TakeRecording(s8 *out)
{
    static float sTaps[LPF_TAPS];
    static float sWin[IN_SAMPLES];
    float y[MIC_RECORD_SAMPLES], mag[MIC_RECORD_SAMPLES], mean = 0, loud, gain;
    int i, k, have = SDL_AtomicGet(&M.have), start = M.onset;
    bool8 heard = M.onset >= 0;
    if (M.dev != 0)
        SDL_PauseAudioDevice(M.dev, 1);
    if (!heard)
    {
        MPNet_Log("microphone: no voice heard in %d seconds", WAIT_SECONDS);
        memset(out, 0, MIC_RECORD_SAMPLES);
        Mic_StopRecording();
        return FALSE;
    }
    if (sTaps[(LPF_TAPS - 1) / 2] == 0)
    {
        float sum = 0, fc = 900.0f / IN_RATE;
        for (k = 0; k < LPF_TAPS; k++)
        {
            float n = k - (LPF_TAPS - 1) / 2.0f, x = 2 * 3.14159265f * fc * n;
            float sinc = n == 0 ? 2 * fc : sinf(x) / (3.14159265f * n);
            float w = 0.42f - 0.5f * cosf(2 * 3.14159265f * k / (LPF_TAPS - 1)) + 0.08f * cosf(4 * 3.14159265f * k / (LPF_TAPS - 1));
            sTaps[k] = sinc * w;
            sum += sTaps[k];
        }
        for (k = 0; k < LPF_TAPS; k++)
            sTaps[k] /= sum;
    }
    for (i = 0; i < IN_SAMPLES; i++)
    {
        sWin[i] = start + i < have ? M.in[start + i] : 0;
        mean += sWin[i];
    }
    mean /= IN_SAMPLES;
    for (i = 0; i < MIC_RECORD_SAMPLES; i++)
    {
        float acc = 0;
        int c = i * (IN_RATE / MIC_RECORD_RATE);
        for (k = 0; k < LPF_TAPS; k++)
        {
            int j = c + k - (LPF_TAPS - 1) / 2;
            if (j >= 0 && j < IN_SAMPLES)
                acc += (sWin[j] - mean) * sTaps[k];
        }
        y[i] = acc / 256.0f;   // (the high byte: signed 8-bit, as Platinum's MIC)
        mag[i] = fabsf(y[i]);
    }
    qsort(mag, MIC_RECORD_SAMPLES, sizeof(float), CompareFloat);
    loud = mag[MIC_RECORD_SAMPLES * 995 / 1000];
    gain = loud > 0 ? 112.0f / loud : 1;
    if (gain > 64)
        gain = 64;
    for (i = 0; i < MIC_RECORD_SAMPLES; i++)
    {
        float v = y[i] * gain;
        int fade = MIC_RECORD_SAMPLES - i, q;
        if (fade < MIC_RECORD_RATE / 50)
            v = v * fade / (MIC_RECORD_RATE / 50);
        q = (int)floorf(v + 0.5f);
        out[i] = (s8)(q < -128 ? -128 : q > 127 ? 127 : q);
    }
    MPNet_Log("microphone: a second from %d ms, brought up %d.%d times", start * 1000 / IN_RATE, (int)gain,
              (int)(gain * 10) % 10);
    Mic_StopRecording();
    return TRUE;
}

void Mic_StopRecording(void)
{
    if (M.dev != 0)
        SDL_CloseAudioDevice(M.dev);
    M.dev = 0;
    M.recording = FALSE;
    M.level = 0;
}

u8 Mic_Level(void)
{
    return M.level > 16 ? 16 : M.level;
}

void Mic_Update(void)
{
    if (M.picking)
        PickUpdate();
    else if (M.recording && !Mic_RecordingDone())
        RecordUpdate();
}
