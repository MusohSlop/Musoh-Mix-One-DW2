/* port/host_windows/audio.c: the sound output (dw2host.dll).

   The port renders 48 kHz stereo 16-bit sound (port/src/audio.c) and asks for it to be played with
   dw2_host->audio_start. This host plays it with waveOut: four buffers of 1024 frames (about 85 ms queued), each
   refilled by calling the port's render function from this file's thread as soon as the device hands it back.

   The device and the thread are opened at start-up, before the game runs: Windows creates threads for the audio
   device, and once the game runs no thread can be created (host_main.c map_ps2_space). */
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
    lx_thread_setup();
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    WaitForSingleObject(start_event, INFINITE);
    for (i = 0; i < NBUF; i++) {
        CALL_IMAGE2(render_fn, bufs[i], FRAMES);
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
                CALL_IMAGE2(render_fn, bufs[i], FRAMES);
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

/* no more sound from this run (it waits for the run that takes its place: host_main.c host_restart) */
void audio_quiet(void)
{
    if (dev)
        waveOutPause(dev);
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

void audio_start(int rate, void (*render)(short *out, int frames))
{
    if (!dev || render_fn)
        return;
    if (rate != RATE)
        host_log("sound: the port renders at %d Hz, the device plays %d Hz", rate, RATE);
    render_fn = render;
    SetEvent(start_event);
}
