/* port/host_windows/audio.c: the sound output (Windows program).

   The port renders 48 kHz stereo 16-bit sound (port/src/audio.c) and asks for it to be played with
   dw2_host->audio_start. This host plays it with waveOut: four buffers of 1024 frames (about 85 ms queued), each
   refilled by calling the port's render function from this file's thread as soon as the device hands it back.
   The device and the thread are opened at start-up, before the game runs. */
#include "host.h"
#include <mmsystem.h>

#define RATE 48000
#define NBUF 4
#define FRAMES 1024

static HWAVEOUT dev;
static HANDLE done_event, start_event;
static WAVEHDR hdr[NBUF];
static short bufs[NBUF][FRAMES * 2];
static void (*volatile render_fn)(short *out, int frames);

static void scale(short *buf, int samples);

static DWORD WINAPI audio_thread(void *arg)
{
    int i;
    (void)arg;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    WaitForSingleObject(start_event, INFINITE);
    for (i = 0; i < NBUF; i++) {
        render_fn(bufs[i], FRAMES);
        scale((short *)bufs[i], (int)(sizeof bufs[i] / 2));
        hdr[i].lpData = (LPSTR)bufs[i];
        hdr[i].dwBufferLength = sizeof bufs[i];
        waveOutPrepareHeader(dev, &hdr[i], sizeof hdr[i]);
        waveOutWrite(dev, &hdr[i], sizeof hdr[i]);
    }
    for (;;) {
        WaitForSingleObject(done_event, INFINITE);
        for (i = 0; i < NBUF; i++)
            if (hdr[i].dwFlags & WHDR_DONE) {
                hdr[i].dwFlags &= ~WHDR_DONE;
                render_fn(bufs[i], FRAMES);
                scale((short *)bufs[i], (int)(sizeof bufs[i] / 2));
                waveOutWrite(dev, &hdr[i], sizeof hdr[i]);
            }
    }
    return 0;
}

/* the volume of everything the host plays, in percent (volume= in dw2.ini; video.c) */
static volatile int out_volume = 100;
void audio_volume(int percent) { out_volume = percent < 0 ? 0 : percent > 100 ? 100 : percent; }

static void scale(short *buf, int samples)
{
    int v = out_volume, i;
    if (v >= 100)
        return;
    for (i = 0; i < samples; i++)
        buf[i] = (short)(buf[i] * v / 100);
}

/* Keep the old game available until the new language has finished loading. */
void audio_suspend(int paused)
{
    if (!dev)
        return;
    if (paused)
        waveOutPause(dev);
    else
        waveOutRestart(dev);
}

void audio_init(void)
{
    WAVEFORMATEX f;
    MMRESULT r;
    memset(&f, 0, sizeof f);
    f.wFormatTag = WAVE_FORMAT_PCM;
    f.nChannels = 2;
    f.nSamplesPerSec = RATE;
    f.wBitsPerSample = 16;
    f.nBlockAlign = 4;
    f.nAvgBytesPerSec = RATE * 4;
    done_event = CreateEventA(0, FALSE, FALSE, 0);
    start_event = CreateEventA(0, TRUE, FALSE, 0);
    r = waveOutOpen(&dev, WAVE_MAPPER, &f, (DWORD_PTR)done_event, 0, CALLBACK_EVENT);
    if (r != MMSYSERR_NOERROR) {
        host_log("sound: no output device (waveOutOpen %u); the game runs silent", r);
        dev = 0;
        return;
    }
    if (!CreateThread(0, 256 << 10, audio_thread, 0, 0, 0)) {
        host_log("sound: cannot start the audio thread");
        waveOutClose(dev);
        dev = 0;
        return;
    }
    host_log("sound: waveOut, %d Hz stereo", RATE);
}

/* no sound device: the mixer is still run at its pace, so the game's sound commands are taken up (as the Linux
   program does, port/host_linux/host_linux.c audio_silent), with the floating-point modes of the thread that
   started the sound, as a Linux thread has its creator's */
static u32 silent_mxcsr;
static u16 silent_fcw;

static DWORD WINAPI audio_silent(void *arg)
{
    static short buf[2 * 800];
    HANDLE timer = CreateWaitableTimerExW(0, 0, 0x00000002 /* CREATE_WAITABLE_TIMER_HIGH_RESOLUTION */, TIMER_ALL_ACCESS);
    (void)arg;
    __asm__ volatile("ldmxcsr %0" : : "m"(silent_mxcsr));
    __asm__ volatile("fldcw %0" : : "m"(silent_fcw));
    for (;;) {
        LARGE_INTEGER due;
        render_fn(buf, 800);
        due.QuadPart = -166670;                 /* 16.667 ms */
        if (timer && SetWaitableTimer(timer, &due, 0, 0, 0, FALSE))
            WaitForSingleObject(timer, INFINITE);
        else
            Sleep(17);
    }
    return 0;
}

void audio_start(int rate, void (*render)(short *out, int frames))
{
    if (render_fn)
        return;
    if (!dev) {
        render_fn = render;
        __asm__ volatile("stmxcsr %0" : "=m"(silent_mxcsr));
        __asm__ volatile("fnstcw %0" : "=m"(silent_fcw));
        if (!CreateThread(0, 256 << 10, audio_silent, 0, 0, 0))
            host_log("sound: cannot start the silent mixer's thread");
        return;
    }
    if (rate != RATE)
        host_log("sound: the port renders at %d Hz, the device plays %d Hz", rate, RATE);
    render_fn = render;
    SetEvent(start_event);
}
