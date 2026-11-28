/* port/src/audio.c: the music stream (koeiAds*) and the sound output (PC build only).

   On the PS2 the music is KOEIADS.IRX on the IOP streaming BGM.BNS from the disc to two SPU voices; the EE side
   (src/library/259_koeiads, not built for the PC) sends it RPC commands. The game calls them from FlushBgmReq:
   koeiAdsPlay(wait, 0, loop, BGM.BNS's first sector, the track's sector offset msBgmFile[n]), SetVolume (0..0x7fff,
   | 0x8000 for mono), SetLoop, Stop, Lock and Unlock, and reads giKoeiAdsStatus (bit 0: playing).

   BGM.BNS (docs/pc_port/disc_inventory.md 3.2): each track is a 2048-byte header {0x800, 44100, 2, 16, n}, then
   SPU ADPCM with the two channels interleaved every 16-byte block (left, right, left, ...; their correlation
   identifies the unit), n blocks per channel. A looping track starts again at its first block flagged loop-start
   (else at the beginning) when it ends.

   Output: 48 kHz stereo 16-bit. The Windows host plays it (dw2_host->audio_start) and calls dw2_audio_render from
   its audio thread. Without a host, DW2_WAV=file writes the output there in step with the vertical blank, for
   headless runs. The game side only sets requests (sequence numbers and values the audio side reads), because the
   game calls in from its vertical-blank handler too, where it must never wait for the audio thread. */
#include "dw2_host.h"

int dw2_disc_read(unsigned int lsn, unsigned int count, unsigned char *out);
char *getenv(const char *name);
void dw2_log(const char *a, const char *b);
int open(const char *path, int flags, ...);
long write(int fd, const void *buf, unsigned int n);

#define OUT_RATE 48000
#define SRC_RATE 44100

int giKoeiAdsStatus;                     /* bit 0: a track plays (read by kSndWrapBGMstatus) */

/* ---------------------------------------------------------------- requests from the game */

static volatile unsigned int req_play_seq, req_stop_seq;
static volatile unsigned int req_lsn, req_loop;
static volatile unsigned int req_volume;   /* koeiAdsSetVolume's word */
static volatile int playing;               /* set by the audio side; also set at once by a play request */

static void trace(const char *what, unsigned int v)
{
    static int on = -1;
    if (on < 0) {
        const char *t = getenv("DW2_TRACE");
        on = 0;
        for (; t && *t; t++)
            if (t[0] == 's' && t[1] == 'n' && t[2] == 'd')
                on = 1;
    }
    if (on) {
        char hex[12];
        int k;
        for (k = 0; k < 8; k++)
            hex[k] = "0123456789abcdef"[(v >> (28 - 4 * k)) & 15];
        hex[8] = 0;
        dw2_log(what, hex);
    }
}

int koeiAdsInit(int arg);
int koeiAdsGetRemoteStatus(void) { return 0; }   /* every command is taken at once */
int koeiAdsAlloc(int wait, int a, int b, int c) { (void)wait; (void)a; (void)b; (void)c; return 0; }
int koeiAdsFree(int wait) { (void)wait; return 0; }
int koeiAdsDefChannel(int wait, int a, int b, int c) { (void)wait; (void)a; (void)b; (void)c; return 0; }
int koeiAdsLock(int wait) { (void)wait; return 0; }      /* the IOP's disc arbitration: nothing to share here */
int koeiAdsUnlock(int wait) { (void)wait; return 0; }
int koeiAdsPause(int wait) { (void)wait; return 0; }
int koeiAdsResume(int wait) { (void)wait; return 0; }

int koeiAdsPlay(int wait, unsigned int flags, int loop, unsigned int base, int track)
{
    (void)wait;
    if (flags & 3) {                     /* by file name: not used by this game */
        dw2_log("koeiAdsPlay by name is not supported", 0);
        return 0;
    }
    trace("snd: koeiAdsPlay sector ", base + (unsigned int)track);
    req_lsn = base + (unsigned int)track;
    req_loop = (unsigned int)loop;
    __sync_synchronize();
    __sync_fetch_and_add(&req_play_seq, 1);
    playing = 1;
    giKoeiAdsStatus |= 1;
    return 0;
}

int koeiAdsStop(int wait)
{
    (void)wait;
    trace("snd: koeiAdsStop ", 0);
    __sync_fetch_and_add(&req_stop_seq, 1);
    playing = 0;
    giKoeiAdsStatus &= ~1;
    return 0;
}

int koeiAdsSetLoop(int wait, int loop) { (void)wait; req_loop = (unsigned int)loop; return 0; }
int koeiAdsSetVolume(int wait, int volume) { (void)wait; trace("snd: koeiAdsSetVolume ", (unsigned int)volume); req_volume = (unsigned int)volume; return 0; }

int koeiAdsGetStatus(int wait)
{
    (void)wait;
    giKoeiAdsStatus = (giKoeiAdsStatus & ~1) | (playing ? 1 : 0);
    return giKoeiAdsStatus;
}

/* ---------------------------------------------------------------- the stream (audio side) */

typedef struct { int h1, h2; } adpcm;
static const int coef[5][2] = { { 0, 0 }, { 60, 0 }, { 115, -52 }, { 98, -55 }, { 122, -60 } };

static void decode_block(const unsigned char *b, adpcm *st, short *out)
{
    int shift = b[0] & 15, filter = b[0] >> 4, i;
    if (filter > 4)
        filter = 0;
    if (shift > 12)
        shift = 9;                       /* as the SPU treats 13-15 */
    for (i = 0; i < 28; i++) {
        int nib = (b[2 + i / 2] >> ((i & 1) * 4)) & 15, s;
        s = ((nib ^ 8) - 8) << 12 >> shift;
        s += (st->h1 * coef[filter][0] + st->h2 * coef[filter][1]) >> 6;
        if (s > 32767) s = 32767;
        if (s < -32768) s = -32768;
        out[i] = (short)s;
        st->h2 = st->h1;
        st->h1 = s;
    }
}

#define CHUNK_SECTORS 16                 /* 32 KB of interleaved blocks: 1024 per channel, 0.65 s */
#define CHUNK_SAMPLES (CHUNK_SECTORS * 2048 / 32 * 28)
static struct {
    unsigned int seen_play, seen_stop;
    int active, loop;
    unsigned int lsn;                    /* the track's header sector */
    unsigned int blocks;                 /* per channel */
    unsigned int next_block;             /* the next block (per channel) to decode */
    int loop_block;                      /* first loop-start block, or -1 */
    adpcm st[2];
    short pcm[2][CHUNK_SAMPLES + 1];     /* decoded, at SRC_RATE; [n] repeats the next chunk's first sample */
    unsigned int have;                   /* samples in pcm */
    unsigned int pos;                    /* 16.16 position in pcm */
    unsigned char raw[CHUNK_SECTORS * 2048];
} bgm;

static int bgm_start(unsigned int lsn)
{
    unsigned int h[5];
    unsigned char sec[2048];
    int i;
    if (dw2_disc_read(lsn, 1, sec))
        return -1;
    for (i = 0; i < 5; i++)
        h[i] = sec[i * 4] | sec[i * 4 + 1] << 8 | sec[i * 4 + 2] << 16 | (unsigned int)sec[i * 4 + 3] << 24;
    if (h[0] != 0x800 || h[2] != 2 || h[3] != 16) {
        dw2_log("BGM.BNS: not a track header", 0);
        return -1;
    }
    bgm.lsn = lsn;
    bgm.blocks = h[4];
    bgm.next_block = 0;
    bgm.loop_block = -1;
    bgm.st[0].h1 = bgm.st[0].h2 = bgm.st[1].h1 = bgm.st[1].h2 = 0;
    bgm.have = 0;
    bgm.pos = 0;
    bgm.active = 1;
    return 0;
}

/* decode the next chunk into pcm; 0 at the end of a track that does not loop */
static int bgm_fill(void)
{
    unsigned int left, n, i, sector, k;
    short keep0 = bgm.have ? bgm.pcm[0][bgm.have - 1] : 0, keep1 = bgm.have ? bgm.pcm[1][bgm.have - 1] : 0;
    (void)keep0; (void)keep1;
    if (bgm.next_block >= bgm.blocks) {
        if (!bgm.loop)
            return 0;
        bgm.next_block = bgm.loop_block >= 0 ? (unsigned int)bgm.loop_block : 0;
    }
    left = bgm.blocks - bgm.next_block;
    n = left < CHUNK_SAMPLES / 28 ? left : CHUNK_SAMPLES / 28;
    /* block pair k (left, right) is at byte 32 * k after the header; read whole sectors */
    sector = bgm.lsn + 1 + bgm.next_block * 32 / 2048;
    k = bgm.next_block * 32 % 2048;
    if (dw2_disc_read(sector, (k + n * 32 + 2047) / 2048, bgm.raw))
        return 0;
    for (i = 0; i < n; i++) {
        const unsigned char *b = bgm.raw + k + i * 32;
        if ((b[1] & 4) && bgm.loop_block < 0)
            bgm.loop_block = (int)(bgm.next_block + i);
        decode_block(b, &bgm.st[0], bgm.pcm[0] + i * 28);
        decode_block(b + 16, &bgm.st[1], bgm.pcm[1] + i * 28);
    }
    bgm.next_block += n;
    bgm.have = n * 28;
    bgm.pcm[0][bgm.have] = bgm.pcm[0][bgm.have - 1];
    bgm.pcm[1][bgm.have] = bgm.pcm[1][bgm.have - 1];
    return 1;
}

static void mix_bgm(int *out, int frames)
{
    const unsigned int step = (unsigned int)((SRC_RATE * 65536.0) / OUT_RATE);
    unsigned int vol = req_volume, v = vol & 0x7fff;
    int mono = (vol & 0x8000) != 0, f;
    int gain = (int)(v * 4096 / 0x3fff);  /* 4096 = full scale at the SPU's 0x3fff */
    if (gain > 8192) gain = 8192;
    if (req_play_seq != bgm.seen_play) {
        bgm.seen_play = req_play_seq;
        bgm.seen_stop = req_stop_seq;
        bgm.loop = req_loop != 0;
        if (bgm_start(req_lsn))
            bgm.active = 0;
    }
    if (req_stop_seq != bgm.seen_stop) {
        bgm.seen_stop = req_stop_seq;
        bgm.active = 0;
    }
    bgm.loop = req_loop != 0;
    if (!bgm.active)
        return;
    for (f = 0; f < frames; f++) {
        unsigned int i = bgm.pos >> 16, frac = bgm.pos & 0xffff;
        int l, r;
        while (i >= bgm.have) {
            bgm.pos -= bgm.have << 16;
            i -= bgm.have;
            if (!bgm_fill()) {
                bgm.active = 0;
                playing = 0;
                return;
            }
        }
        l = bgm.pcm[0][i] + (int)(((long long)(bgm.pcm[0][i + 1] - bgm.pcm[0][i]) * frac) >> 16);
        r = bgm.pcm[1][i] + (int)(((long long)(bgm.pcm[1][i + 1] - bgm.pcm[1][i]) * frac) >> 16);
        if (mono)
            l = r = (l + r) / 2;
        out[f * 2] += l * gain >> 12;
        out[f * 2 + 1] += r * gain >> 12;
        bgm.pos += step;
    }
}

/* ---------------------------------------------------------------- output */

void dw2_audio_render(short *out, int frames)
{
    static int mix[2 * 4096];
    int f, done = 0;
    while (done < frames) {
        int n = frames - done > 4096 ? 4096 : frames - done;
        for (f = 0; f < n * 2; f++)
            mix[f] = 0;
        mix_bgm(mix, n);
        for (f = 0; f < n * 2; f++) {
            int s = mix[f];
            out[done * 2 + f] = (short)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
        }
        done += n;
    }
}

static int wav_fd = -2;

/* headless: DW2_WAV, written at the vertical blank (platform.c) */
void dw2_audio_tick(void)
{
    static short buf[2 * 800];
    if (wav_fd == -2) {
        const char *p = getenv("DW2_WAV");
        wav_fd = -1;
        if (p && !(dw2_host && dw2_host->audio_start)) {
            static const unsigned char hdr[44] = {
                'R', 'I', 'F', 'F', 0xff, 0xff, 0xff, 0x7f, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0,
                1, 0, 2, 0, 0x80, 0xbb, 0, 0, 0x00, 0xee, 0x02, 0, 4, 0, 16, 0,
                'd', 'a', 't', 'a', 0xdb, 0xff, 0xff, 0x7f };
            wav_fd = open(p, 0x241, 0644);
            if (wav_fd >= 0)
                write(wav_fd, hdr, 44);
        }
    }
    if (wav_fd < 0)
        return;
    dw2_audio_render(buf, 800);          /* 48000 / 60 */
    write(wav_fd, buf, sizeof buf);
}

int koeiAdsInit(int arg)
{
    static int started;
    (void)arg;
    if (!started && dw2_host && dw2_host->version >= 2 && dw2_host->audio_start) {
        started = 1;
        dw2_host->audio_start(OUT_RATE, dw2_audio_render);
    }
    return 0;
}
