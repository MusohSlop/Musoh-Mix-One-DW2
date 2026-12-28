/* port/src/audio.c: the music stream (koeiAds*) and the sound output (PC build only).

   On the PS2 the music is KOEIADS.IRX on the IOP streaming BGM.BNS from the disc to two SPU voices; the EE side
   (src/library/259_koeiads, not built for the PC) sends it RPC commands. The game calls them from FlushBgmReq:
   koeiAdsPlay(wait, 0, loop, BGM.BNS's first sector, the track's sector offset msBgmFile[n]), SetVolume (0..0x7fff,
   | 0x8000 for mono), SetLoop, Stop, Lock and Unlock, and reads giKoeiAdsStatus (bit 0: playing; bit 6: the disc
   is free for the game, after Lock).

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
void *memset(void *p, int c, __SIZE_TYPE__ n);
void dw2_log(const char *a, const char *b);
int open(const char *path, int flags, ...);
long write(int fd, const void *buf, __SIZE_TYPE__ n);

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
/* The disc loader (006_cdlib SectorReadListCallback) asks the stream to let go of the disc while a track plays
   and waits for status bit 0x40 (kSndWrapBGMstatus bit 3) before it reads. On the PS2 the music goes on from the
   IOP's buffer meanwhile; here the stream never holds the disc, so locking only reports it. */
int koeiAdsLock(int wait) { (void)wait; trace("snd: koeiAdsLock ", 0); giKoeiAdsStatus |= 0x40; return 0; }
int koeiAdsUnlock(int wait) { (void)wait; trace("snd: koeiAdsUnlock ", 0); giKoeiAdsStatus &= ~0x40; return 0; }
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
    unsigned char raw[(CHUNK_SECTORS + 1) * 2048];   /* (+1: a chunk that starts partway into a sector, after a loop, spans 17) */
} *bgm_p;
#define bgm (*bgm_p)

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

/* ---------------------------------------------------------------- sound effects and voices (kesSnd*)

   On the PS2, KESSOUND.IRX drives Sony's hardware synthesizer on the IOP: a bank is an HD header in IOP memory
   and a BD body of SPU ADPCM in SPU memory, bound to a "port" (kesSndHSynLoad). The game (045_msnd) sends batches
   of 32-bit words (kesSndProcessBatch); the formats follow from its encoders:

     bit 31 set      program: port 25-27, program 14-24, volume 7-13, pan 0-6 (bits 28-30: 7 or 6)
     type 2 (28-30)  note on for the port's program: port 25-27, velocity 7-13, note 0-6
                     (velocity 0: that note of the port off)
     type 4          tagged note on: port, note 14-20, tag 7-13, velocity 0-6; velocity 0 ends the tag's notes
     type 5          the tag's volume (0-6); type 6: the tag's pan (0-6)
     type 1          by bits 20-24: 0x04 all of the port's notes off (msSeAllOff), 0x0e all of its sound off
                     (before a bank is replaced), 0x10 the port's volume, 0-0x3fff in bits 0-13 (msSeSetVolume:
                     the SE VOLUME setting)

   Port 8 is driven directly (kesSndHSynChProgram/ChVolume/ChNoteOn/ChNoteOff/GetChStat): the voice lines; its
   volume is kesSndHSynSetVolume's.

   HD (the "SCEI" chunks Vers, Head, Vagi, Smpl, Sset, Prog): Head gives the chunks' offsets; a program has its
   splits (sample set, note range, volume, transpose), a sample set its samples by velocity, a sample its VAG, base
   note, pan and volume, a VAG its offset in the BD and its sample rate.

   Pitch: a sample sounds as recorded when the note played, plus the split's and the program's transpose, is its
   base note. The banks use that everywhere: a program of voice lines has one split for each line, on the notes
   60, 61, 62, ... with the transposes 0, -1, -2, ..., all samples with base note 60, so that every line plays as
   recorded; the common bank gives each line five notes (58-62 with 0, 63-67 with -5, ...) for a little higher or
   lower. (Until 2026-11-29 the transposes were left out, and two thirds of all samples played up to 30 semitones
   too high.) The detunes are 0 in every bank of the five discs and are not applied.

   Level: program volume x split volume x sample volume (each with 128 as 1), the port's load volume, the channel
   or tag volume and the velocity (127 as 1), the port's volume (0x3fff as 1), and the master volume. Voices are SPU
   ADPCM with the SPU's loop flags. Every sample of the five discs has the same envelope (ADSR1 0x80ff, ADSR2
   0xdfe7 or 0xdfe5: at once to full level, held, a release of a few milliseconds), so the level is constant while
   the note is held and a released voice fades out over 20 ms.

   The SPU set-up (kesSndSdProcBatch, InitSnd's list): both cores mix their voices dry and through the effect unit
   (MMIX 0xf00, and 0xf0c on core 1, which also takes core 0's output in). Core 1's master volume
   (kSndWrapSetMasterVolume: 0 while the sound is set up, 0x3fff after) is the master volume of everything here.

   Reverb. InitSnd sets core 0's effect unit to the SPU's "studio B" room and turns core 1's off
   (kesSndHSynSetEffectAttr; the driver passes the words on to the hardware synthesizer, which sets the mode,
   enables the unit when the mode is not "off", and sets the unit's return volume from the two last words:
   0xfff of 0x8000, an eighth). A sample goes to the effect unit when bits 2 and 3 of its SPU attribute (Smpl +41)
   say so: all but six samples of a US disc have 0x3f, both cores and everything. So a sound has the room on it
   when its voice is one of core 0's. The synthesizer takes a voice of the core that has more of them free, core 0
   when equal; core 1 has two fewer to give (22 and 23 are the music's: kesSndHSynReserveVoice), so the first three
   sounds at a time are core 0's and from there on they alternate. The music never has reverb (core 1).
   (Until 2026-11-29 this note read the MMIX words as "dry only" and no reverb was made: wrong.) */

/* The banks as the game loads them. Each HD the game loads (kesSndLoadToMem) and each BD (kesSndLoadVoice) is kept
   here as a block of its own, named by the handle the game gave it: an IOP or SPU address the game allocated, used
   only as a name (kesSndHSynLoad binds a port to the HD and the BD by those names). A load whose bytes fall inside
   the bytes of a block already kept goes into it; any other is a block of its own and replaces the blocks it
   overlaps (their bytes were written over on the PS2). Blocks live outside the emulated RAM window (dw2_big_alloc) and are reused in place. */
typedef struct { unsigned int name, len, cap; unsigned char *data; unsigned int gen; } snd_block;
static unsigned int block_gen;          /* (gen: bumped whenever a load writes a block: its decoded samples are old) */
#define SND_BLOCKS 48
static snd_block hd_blocks[SND_BLOCKS], bd_blocks[SND_BLOCKS];
void *dw2_big_alloc(unsigned int size);
__attribute__((constructor(120))) static void audio_memory(void)
{
    bgm_p = dw2_big_alloc(sizeof *bgm_p);
}

/* a free entry with memory for n bytes (its old memory reused when big enough); -1 if none */
static int block_free(snd_block *t, unsigned int n)
{
    int k;
    for (k = 0; k < SND_BLOCKS; k++)
        if (!t[k].len && t[k].data && t[k].cap >= n)
            return k;
    for (k = 0; k < SND_BLOCKS; k++)
        if (!t[k].len && !t[k].data) {
            t[k].cap = n < 0x10000u ? 0x10000u : (n + 0xffffu) & ~0xffffu;
            t[k].data = dw2_big_alloc(t[k].cap);
            return k;
        }
    return -1;
}

/* the block a load of n bytes named `name` goes into, and where in it; 0 if none can be had. Loads are kept as
   sound memory keeps them: a load inside a block is written into it; one that overlaps blocks makes one block of
   their union, their bytes outside the load kept */
static unsigned char *block_load(snd_block *t, unsigned int name, unsigned int n)
{
    unsigned int lo = name, hi = name + n;
    int k, d, any = 0;
    for (k = 0; k < SND_BLOCKS; k++)            /* inside a block kept (a part of it loaded again) */
        if (t[k].len && name >= t[k].name && name - t[k].name + n <= t[k].len)
            return t[k].gen = ++block_gen, t[k].data + (name - t[k].name);
    for (k = 0; k < SND_BLOCKS; k++)            /* the union of the blocks it overlaps */
        if (t[k].len && name < t[k].name + t[k].len && t[k].name < name + n) {
            if (t[k].name < lo) lo = t[k].name;
            if (t[k].name + t[k].len > hi) hi = t[k].name + t[k].len;
            any = 1;
        }
    if ((d = block_free(t, hi - lo)) < 0)
        return 0;
    if (any) {
        __builtin_memset(t[d].data, 0, hi - lo);
        for (k = 0; k < SND_BLOCKS; k++)
            if (k != d && t[k].len && t[k].name < hi && lo < t[k].name + t[k].len) {
                __builtin_memcpy(t[d].data + (t[k].name - lo), t[k].data, t[k].len);
                t[k].len = 0;
            }
    }
    t[d].name = lo;
    t[d].len = hi - lo;
    t[d].gen = ++block_gen;
    return t[d].data + (name - lo);
}

/* the block holding the byte named `name`, and where in it; 0 if none */
static const snd_block *block_at(const snd_block *t, unsigned int name, unsigned int *at)
{
    int k;
    for (k = 0; k < SND_BLOCKS; k++)
        if (t[k].len && name >= t[k].name && name - t[k].name < t[k].len) {
            *at = name - t[k].name;
            return &t[k];
        }
    return 0;
}

typedef struct { unsigned int hd, bd; int volume, voices; int program, pvol, ppan; int loaded; int master; } snd_port;
static snd_port ports[16];
static volatile int master_l = 0x3fff, master_r = 0x3fff;   /* core 1's MVOLL and MVOLR */
static volatile int mono_out;            /* kesSndHSynSetOutputMode: the voices in mono */
__attribute__((constructor(121))) static void ports_full(void)
{
    int i;
    for (i = 0; i < 16; i++)
        ports[i].master = 0x3fff;        /* a port's volume until the game sets it */
}

#define VOICES 48
typedef struct {
    int active, port, tag, note, released;
    int rr, rexp;                         /* the envelope's release: its rate (0 to 31) and whether exponential */
    unsigned int rwait;
    const struct snd_pcm *s;              /* the sample, decoded (pcm_sample) */
    unsigned int pos, frac;               /* the place in it: s->p[pos] and the fraction (16 bits) after it */
    unsigned int step;                    /* 16.16 samples per output sample */
    int gain_l, gain_r, vol, pan;         /* gain in 1/4096 */
    int level, kvol, vel;                 /* the bank's level in 1/4096; the channel or tag volume and the velocity */
    int fade;                             /* the envelope after key off: 0x7fff down to 0 */
    int core, fx;                         /* the SPU core whose voice this is; effect sends: 1 left, 2 right */
    unsigned int age;
} snd_voice;
static snd_voice voices[VOICES];
static unsigned int voice_age;

/* The samples as 16-bit PCM (native plan, Step 8). A sample is decoded once, the first time a note plays it, by
   the same walk through its ADPCM blocks the SPU makes: the loop-start flag sets the loop point, the end flag ends
   the sample or (with the repeat flag) goes back to the loop point with the decoder's history as it is, and a
   sample whose bytes run past the end of its BD goes on into the BD loaded next to it. p[0] is 0 and p[i] the
   i-th sample (the voice plays between p[pos] and p[pos + 1]); n samples are kept. A looping sample is decoded
   pass after pass until a pass starts with the history and loop point of an earlier one: from there on it
   repeats, and a voice past n goes back by `period`. A sample stays decoded until a load writes one of the blocks
   its bytes came from (their generation then differs) and no voice plays it. Decoding on the audio side, when the
   note starts, keeps the game thread's loads and the mixer from touching the same samples. */
typedef struct snd_pcm {
    const snd_block *b[2];                /* the blocks its bytes came from (the second if it ran past the first) */
    unsigned int g[2];                    /* at these generations */
    unsigned int at;                      /* its first ADPCM block in b[0] */
    short *p;
    unsigned int n, period, cap, used;
} snd_pcm;
#define PCM_SLOTS 384
#define PCM_MAX (1u << 22)                /* samples a decode may make (95 s at 44.1 kHz) */
#define PCM_JUMPS 32                      /* passes of a loop compared for its repeat */
static snd_pcm *pcm_slots;                 /* (dw2_big_alloc: outside the game's memory, so the heap starts where it did) */
static short *pcm_work;
static unsigned int pcm_clock;

static int pcm_current(const snd_pcm *s)
{
    return s->p && s->b[0]->gen == s->g[0] && (!s->b[1] || s->b[1]->gen == s->g[1]);
}

static int pcm_playing(const snd_pcm *s)
{
    int i;
    for (i = 0; i < VOICES; i++)
        if (voices[i].active && voices[i].s == s)
            return 1;
    return 0;
}

/* the sample whose first ADPCM block is at byte `at` of BD block bd, decoded */
static const snd_pcm *pcm_sample(const snd_block *bd, unsigned int at)
{
    struct { int h1, h2; const snd_block *lb; unsigned int la, n; } jump[PCM_JUMPS];
    const snd_block *cur = bd, *loop_bd = bd, *second = 0;
    unsigned int addr = at, loop_addr = at, n = 0, period = 0, i;
    int jumps = 0;
    adpcm st = { 0, 0 };
    snd_pcm *s = 0;
    if (!pcm_slots) {
        pcm_slots = dw2_big_alloc(PCM_SLOTS * sizeof *pcm_slots);
        __builtin_memset(pcm_slots, 0, PCM_SLOTS * sizeof *pcm_slots);
    }
    for (i = 0; i < PCM_SLOTS; i++)
        if (pcm_slots[i].b[0] == bd && pcm_slots[i].at == at && pcm_current(&pcm_slots[i])) {
            pcm_slots[i].used = ++pcm_clock;
            return &pcm_slots[i];
        }
    if (!pcm_work)
        pcm_work = dw2_big_alloc((PCM_MAX + 1) * sizeof *pcm_work);
    pcm_work[0] = 0;
    addr -= 16;                           /* (the first step goes to the first block) */
    while (n + 28 <= PCM_MAX) {
        const unsigned char *b;
        addr += 16;
        if (addr + 16 > cur->len) {       /* past the BD's end: on into the BD loaded next to it, if any */
            unsigned int a2;
            const snd_block *next = block_at(bd_blocks, cur->name + cur->len, &a2);
            if (!next || a2 || addr - cur->len + 16 > next->len)
                break;
            addr -= cur->len;
            cur = next;
            if (cur != bd)
                second = cur;
        }
        b = cur->data + addr;
        if (b[1] & 4) {
            loop_addr = addr;
            loop_bd = cur;
        }
        decode_block(b, &st, pcm_work + 1 + n);
        n += 28;
        if (b[1] & 1) {
            if (!(b[1] & 2))
                break;                    /* the end of the sample */
            for (i = 0; i < (unsigned int)jumps; i++)
                if (jump[i].h1 == st.h1 && jump[i].h2 == st.h2 && jump[i].lb == loop_bd && jump[i].la == loop_addr)
                    break;
            if (i < (unsigned int)jumps) {
                period = n - jump[i].n;   /* this pass starts as an earlier one did: from there it repeats */
                break;
            }
            if (jumps == PCM_JUMPS) {
                period = n - jump[jumps - 1].n;   /* (not seen to repeat: the last pass again and again) */
                break;
            }
            jump[jumps].h1 = st.h1; jump[jumps].h2 = st.h2;
            jump[jumps].lb = loop_bd; jump[jumps].la = loop_addr; jump[jumps].n = n;
            jumps++;
            addr = loop_addr - 16;
            cur = loop_bd;
        }
    }
    /* a slot: one no longer current and not playing, else the least recently used that is not playing */
    for (i = 0; i < PCM_SLOTS && !s; i++)
        if (!pcm_slots[i].p || (!pcm_current(&pcm_slots[i]) && !pcm_playing(&pcm_slots[i])))
            s = &pcm_slots[i];
    if (!s)
        for (i = 0; i < PCM_SLOTS; i++)
            if (!pcm_playing(&pcm_slots[i]) && (!s || pcm_slots[i].used < s->used))
                s = &pcm_slots[i];
    if (!s)
        return 0;
    if (s->cap < n + 1) {                 /* (memory outside the game's; a slot's old memory is let go) */
        s->cap = n + 1 > 2 * s->cap ? (n + 1 + 0xffffu) & ~0xffffu : 2 * s->cap;
        s->p = dw2_big_alloc(s->cap * sizeof *s->p);
    }
    __builtin_memcpy(s->p, pcm_work, (n + 1) * sizeof *s->p);
    s->b[0] = bd; s->g[0] = bd->gen;
    s->b[1] = second; s->g[1] = second ? second->gen : 0;
    s->at = at;
    s->n = n;
    s->period = period;
    s->used = ++pcm_clock;
    return s;
}

static unsigned int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned int rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }

/* an HD chunk by Head's slot (0 Prog, 1 Sset, 2 Smpl, 3 Vagi), and entry k of it; the HD at `at` in block b */
static const unsigned char *hd_entry(const snd_block *b, unsigned int at, int slot, unsigned int k)
{
    unsigned int off, max, len = b ? b->len - at : 0;
    const unsigned char *c, *hd = b ? b->data + at : 0;
    if (!hd || len < 0x40 || rd32(hd + 0x10 + 4) != 0x48656164u)   /* "daeH" read as little-endian "Head" */
        return 0;
    off = rd32(hd + 0x10 + 0x14 + slot * 4);
    if (off == 0xffffffffu || off + 16 > len)
        return 0;
    c = hd + off;
    max = rd32(c + 12);
    if (k > max)
        return 0;
    off = rd32(c + 16 + k * 4);
    return off == 0xffffffffu ? 0 : c + off;
}

/* 2^(semitones/12) as 16.16 */
static unsigned int pitch_ratio(int cents100)
{
    static const unsigned int semis[12] = { 65536, 69433, 73562, 77936, 82570, 87480, 92682, 98193, 104032, 110218,
                                            116772, 123715 };
    int s = cents100 / 100, oct;
    unsigned int r;
    if (cents100 < 0 && cents100 % 100) s--;
    oct = s >= 0 ? s / 12 : -((11 - s) / 12);
    r = semis[s - oct * 12];
    return oct >= 0 ? r << oct : r >> -oct;
}

/* DW2_TRACE=snd: every note as it starts (port, program, note, and how far from the sample's own pitch) */
static void trace_note(int port, int program, int note, int semis)
{
    trace("snd: note port/program/note/semitones ", (unsigned int)port << 24 | (unsigned int)(program & 0xff) << 16 |
          (unsigned int)(note & 0xff) << 8 | (unsigned int)(semis & 0xff));
}

static void voice_gain(snd_voice *v)
{
    int pan = v->pan < 0 ? 0 : v->pan > 127 ? 127 : v->pan;
    v->vol = v->level * v->kvol / 127 * v->vel / 127;
    v->gain_l = v->vol * (pan <= 64 ? 64 : 127 - pan) / 64;
    v->gain_r = v->vol * (pan >= 64 ? 64 : pan) / 64;
}

static void start_note(int port, int program, int note, int velocity, int vol, int pan, int tag)
{
    snd_port *p = &ports[port & 15];
    unsigned int hd_at = 0, bd_at = 0;
    const snd_block *hd = block_at(hd_blocks, p->hd, &hd_at), *bd = block_at(bd_blocks, p->bd, &bd_at);
    const unsigned char *prog, *split = 0, *sset, *smpl, *vagi;
    unsigned int i, n, best = 0, count = 0;
    snd_voice *v = 0;
    int base, rate, svol, span, semis;
    if (!p->loaded || !bd || !(prog = hd_entry(hd, hd_at, 0, (unsigned int)program)))
        return;
    n = prog[4];
    for (i = 0; i < n; i++) {
        const unsigned char *s = prog + rd32(prog) + i * prog[5];
        if (note >= s[2] && note <= s[4]) { split = s; break; }
    }
    if (!split)
        split = prog + rd32(prog);
    if (!(sset = hd_entry(hd, hd_at, 1, rd16(split))))
        return;
    smpl = 0;
    for (i = 0; i < sset[3] && !smpl; i++)
        if (velocity >= sset[1] && velocity <= sset[2])
            smpl = hd_entry(hd, hd_at, 2, rd16(sset + 4 + i * 2));
    if (!smpl && !(smpl = hd_entry(hd, hd_at, 2, rd16(sset + 4))))
        return;
    if (!(vagi = hd_entry(hd, hd_at, 3, rd16(smpl))))
        return;
    base = smpl[11];
    rate = (int)rd16(vagi + 4);
    svol = smpl[16];
    span = smpl[13];
    /* a free voice; else the oldest of this port's once it uses its share, else the oldest */
    for (i = 0; i < VOICES; i++) {
        if (!voices[i].active) { if (!v) v = &voices[i]; continue; }
        if (voices[i].port == port) {
            count++;
            if (!best || voices[i].age < voices[best - 1].age) best = i + 1;
        }
    }
    if (p->voices && count >= (unsigned int)p->voices && best)
        v = &voices[best - 1];
    if (!v) {
        v = &voices[0];
        for (i = 1; i < VOICES; i++)
            if (voices[i].age < v->age) v = &voices[i];
    }
    if (!v->active) {
        /* a free voice: of the core the sample allows (Smpl +41: 0x10 core 0, 0x20 core 1); with both, of the
           core with more free voices, core 0 when equal (24 there, 22 on core 1 beside the music's two) */
        int used[2] = { 0, 0 }, want = smpl[41] & 0x30;
        for (i = 0; i < VOICES; i++)
            if (voices[i].active)
                used[voices[i].core & 1]++;
        v->core = want == 0x10 ? 0 : want == 0x20 ? 1 : 24 - used[0] < 22 - used[1];
        if (used[v->core] >= (v->core ? 22 : 24))
            v->core ^= 1;
    }                                     /* a voice taken from another sound stays its core's */
    v->fx = smpl[41] >> 2 & 3;
    v->active = 0;
    v->port = port;
    v->tag = tag;
    v->note = note;
    v->released = 0;
    v->fade = 0x7fff;
    /* the sample's envelope (Smpl +18 ADSR1, +20 ADSR2). Every bank of the game has 80ff for the first: full
       level at once and held; so only the second's release is played: its rate and its curve. */
    v->rr = (int)(rd16(smpl + 20) & 31);
    v->rexp = (int)(rd16(smpl + 20) >> 5 & 1);
    v->rwait = 0;
    v->s = pcm_sample(bd, bd_at + rd32(vagi));
    v->pos = v->frac = 0;
    /* the note with the split's and the program's transpose, against the sample's base note */
    semis = note + (signed char)split[18] + (signed char)prog[8] - base;
    v->step = (unsigned int)(((unsigned long long)rate * pitch_ratio(semis * 100) / OUT_RATE));
    v->level = 4096 * prog[6] / 128 * split[16] / 128 * svol / 128 * (p->volume ? p->volume : 100) / 127;
    v->kvol = vol > 127 ? 127 : vol;
    v->vel = velocity;
    v->pan = pan + ((signed char)prog[7] - 64) + ((signed char)split[17] - 64) + (span - 64);
    trace_note(port, program, note, semis);
    voice_gain(v);
    v->age = ++voice_age;
    v->active = v->s != 0;
}

static void release(int port, int tag, int all)
{
    int i;
    for (i = 0; i < VOICES; i++)
        if (voices[i].active && voices[i].port == port && (all || voices[i].tag == tag))
            voices[i].released = 1;
}

/* a note on with velocity 0: that note of the port off (the ones started without a tag) */
static void release_note(int port, int note)
{
    int i;
    for (i = 0; i < VOICES; i++)
        if (voices[i].active && voices[i].port == port && voices[i].tag == -1 && voices[i].note == note)
            voices[i].released = 1;
}

static void tag_set(int port, int tag, int vol, int pan)
{
    int i;
    for (i = 0; i < VOICES; i++)
        if (voices[i].active && voices[i].port == port && voices[i].tag == tag) {
            if (vol >= 0) voices[i].kvol = vol;
            if (pan >= 0) voices[i].pan = pan;
            voice_gain(&voices[i]);
        }
}

/* the batch words (above) */
static void run_word(unsigned int w)
{
    int port = (int)((w >> 25) & 7), type = (int)((w >> 28) & 7);
    snd_port *p = &ports[port];
    if (w & 0x80000000u) {
        p->program = (int)((w >> 14) & 0x7ff);
        p->pvol = (int)((w >> 7) & 0x7f);
        p->ppan = (int)(w & 0x7f);
        return;
    }
    switch (type) {
    case 1:
        switch ((w >> 20) & 0x1f) {
        case 0x10: p->master = (int)(w & 0x3fff); break;         /* msSeSetVolume */
        default: release(port, 0, 1); break;                     /* 0x04 all notes off, 0x0e all sound off */
        }
        break;
    case 2:
        if ((w >> 7) & 0x7f)
            start_note(port, p->program, (int)(w & 0x7f), (int)((w >> 7) & 0x7f), p->pvol, p->ppan, -1);
        else
            release_note(port, (int)(w & 0x7f));
        break;
    case 4: {
        int note = (int)((w >> 14) & 0x7f), tag = (int)((w >> 7) & 0x7f), vel = (int)(w & 0x7f);
        if (vel)
            start_note(port, p->program, note, vel, p->pvol, p->ppan, tag);
        else
            release(port, tag, 0);
        break;
    }
    case 5: tag_set(port, (int)((w >> 7) & 0x7f), (int)(w & 0x7f), -1); break;
    case 6: tag_set(port, (int)((w >> 7) & 0x7f), -1, (int)(w & 0x7f)); break;
    default: break;
    }
}

/* Commands go to the audio side through a ring that both the game's main code and its vertical-blank handler
   (which can interrupt it at any point) write: a slot is reserved by an atomic counter and marked full last. */
#define RING 4096
typedef struct { volatile unsigned int full; unsigned int op, a, b, c, d; } snd_cmd;
static snd_cmd ring[RING];
static volatile unsigned int ring_reserve, ring_read;
enum { OP_WORD = 1, OP_DIRECT_PROGRAM, OP_DIRECT_VOLUME, OP_DIRECT_ON, OP_DIRECT_OFF, OP_ALL_OFF, OP_PORT_VOLUME };

static volatile int output_on;         /* a host plays the sound, or DW2_WAV takes it: else commands are dropped */

static void push(unsigned int op, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    if (!output_on)
        return;
    unsigned int k;
    /* A slot is reserved only when there is room: a reserved slot that is never marked full stops run_commands
       there for good (every later command was dropped too, so all sound stopped for the session). */
    do {
        k = ring_reserve;
        if (k - ring_read >= RING)
            return;                       /* the audio side is far behind (no output): drop */
    } while (!__sync_bool_compare_and_swap(&ring_reserve, k, k + 1));
    snd_cmd *s = &ring[k % RING];
    s->op = op; s->a = a; s->b = b; s->c = c; s->d = d;
    __sync_synchronize();
    s->full = k + 1;
}

static int direct_program[16], direct_volume[16];

static void run_commands(void)
{
    for (;;) {
        snd_cmd *s = &ring[ring_read % RING];
        if (s->full != ring_read + 1)
            break;
        switch (s->op) {
        case OP_WORD: run_word(s->a); break;
        case OP_DIRECT_PROGRAM: direct_program[s->a & 15] = (int)s->b; break;
        case OP_DIRECT_VOLUME: direct_volume[s->a & 15] = (int)(s->b > 127 ? 127 : s->b); break;   /* (msSeSetVolume
                                              passes its 14-bit volume through an unsigned char: 255 at full) */
        case OP_DIRECT_ON:
            start_note((int)s->a & 15, direct_program[s->a & 15], (int)s->b, (int)s->c,
                       direct_volume[s->a & 15] ? direct_volume[s->a & 15] : 127, 64, 1000 + (int)s->b);
            break;
        case OP_DIRECT_OFF: release((int)s->a & 15, 1000 + (int)s->b, 0); break;
        case OP_ALL_OFF: release((int)s->a & 15, 0, 1); break;
        case OP_PORT_VOLUME: ports[s->a & 15].master = (int)(s->b > 0x3fff ? 0x3fff : s->b); break;
        }
        s->full = 0;
        __sync_synchronize();
        ring_read++;
    }
}

static int wav_fd;                       /* (below: DW2_WAV's file, -3 lockstep, -1 neither, -2 not yet known) */
/* wait until the audio side has run every command so far (bank loads overwrite what voices may still read) */
static void drain(void)
{
    int n = 0;
    struct dw2_ts { long s, ns; } nap = { 0, 1000000 };
    int nanosleep(const struct dw2_ts *, struct dw2_ts *);
    if (!(dw2_host && dw2_host->audio_start) || wav_fd >= 0 || wav_fd == -3)
        return;                          /* (DW2_WAV or lockstep: the mixer runs only at the tick, never during a load) */
    while (ring_read != ring_reserve && n++ < 50)
        nanosleep(&nap, 0);
}

/* DW2_SNDQUIRK=1 (a test switch): play the first sample of every 28-sample block as the mixer did until
   2026-12-01, interpolated from the block before's second-to-last sample instead of its last (it kept pcm[27] of
   pcm[1..28]), so that a sound capture can be compared with one made before; the decoding to PCM is otherwise
   the same sample for sample */
static int boundary_quirk = -1;

static void mix_voices(int *out, int *wet, int frames)
{
    int i, f;
    if (boundary_quirk < 0)
        boundary_quirk = getenv("DW2_SNDQUIRK") != 0;
    run_commands();
    for (i = 0; i < VOICES; i++) {
        snd_voice *v = &voices[i];
        int pm;
        if (!v->active)
            continue;
        pm = ports[v->port & 15].master;      /* the port's volume, 0x3fff as 1 */
        for (f = 0; f < frames; f++) {
            const short *p = v->s->p;
            unsigned int k = v->pos;
            int s;
            if (k >= v->s->n) {
                /* The sample ended (its last block played; the SPU mutes the voice there. What follows in sound
                   memory is not the sample's: a filler block that decodes to full-scale steps, and the next
                   sample; playing on into it put a short high beep after every sound), or a loop goes on. */
                if (!v->s->period) { v->active = 0; break; }
                while (k >= v->s->n)
                    k -= v->s->period;
                v->pos = k;
            }
            {
                int left = p[k];
                if (boundary_quirk && k && !(k % 28))
                    left = p[k - 1];      /* DW2_SNDQUIRK=1: as the block decoder before 2026-12-01 played it */
                s = left + (int)(((long long)(p[k + 1] - left) * v->frac) >> 16);
            }
            if (v->released) {
                /* key off: the SPU's release, one step a sample at 48 kHz (the output's rate): 8 << (11 - rate)
                   of 0x8000 a step, every 1 << (rate - 11) samples past rate 11; times the level when
                   exponential (the banks have rates 0, 5, 7 and 11, exponential: 7 is down to a hundredth
                   in 25 ms) */
                if (v->rr <= 11 || !(++v->rwait & ((1u << (v->rr - 11)) - 1))) {
                    int step = 8 << (v->rr < 11 ? 11 - v->rr : 0);
                    if (v->rexp)
                        step = (int)(((long long)step * v->fade) >> 15);
                    v->fade -= step < 1 ? 1 : step;
                }
                if (v->fade < 16) { v->active = 0; break; }
                s = s * v->fade >> 15;
            }
            s = s * pm >> 14;
            {
                int l, r;
                if (mono_out)
                    l = r = s * (v->gain_l + v->gain_r) >> 13;
                else
                    l = s * v->gain_l >> 12, r = s * v->gain_r >> 12;
                out[f * 2] += l;
                out[f * 2 + 1] += r;
                if (!v->core) {           /* core 0's effect unit hears the voice as its volumes leave it */
                    if (v->fx & 1) wet[f * 2] += l;
                    if (v->fx & 2) wet[f * 2 + 1] += r;
                }
            }
            v->frac += v->step;
            v->pos += v->frac >> 16;
            v->frac &= 0xffff;
        }
    }
}

/* ---------------------------------------------------------------- the SPU2's reverb (core 0's effect unit)

   The unit is the PlayStation's: a delay memory that four first-order "wall" filters write (each channel's own
   echo and the other's), four comb taps read, and two all-pass stages finish. On the PS2 it works on one channel
   a sample, left and right in turn (24 kHz each), its input brought down and its output brought up through a
   39-tap half-band filter, and its place in the memory moves one word for each pair. A mode is 32 words: two
   all-pass lengths, ten volumes, twenty places in the memory (in 4-word units) and the two input volumes. The
   words of "studio B" below are the SPU's standard preset as documented for the PlayStation ("studio medium");
   read against the game's own LIBSD.IRX, mode 3: the same 32 words, and the memory's length 0x908 * 8 words.
   The game uses no other mode; any other is treated as off. */
enum { dAPF1, dAPF2, vIIR, vCOMB1, vCOMB2, vCOMB3, vCOMB4, vWALL, vAPF1, vAPF2, mLSAME, mRSAME, mLCOMB1, mRCOMB1,
       mLCOMB2, mRCOMB2, dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4, dLDIFF, dRDIFF,
       mLAPF1, mRAPF1, mLAPF2, mRAPF2, vLIN, vRIN };
static const unsigned short studio_b[32] = {
    0x00b1, 0x007f, 0x70f0, 0x4fa8, 0xbce0, 0x4510, 0xbef0, 0xb4c0, 0x5280, 0x4ec0, 0x0904, 0x076b, 0x0824, 0x065f,
    0x07a2, 0x0616, 0x076c, 0x05ed, 0x05ec, 0x042e, 0x050f, 0x0305, 0x0462, 0x02b7, 0x042f, 0x0265, 0x0264, 0x01b2,
    0x0100, 0x0080, 0x8000, 0x8000 };
#define REV_SIZE (0x908 << 3)
/* the half-band filter: 16384 in the middle, these at 1, 3, ... 19 samples to either side (of 32768) */
static const short rev_fir[10] = { 10246, -2960, 1332, -616, 266, -103, 35, -10, 2, -1 };
static struct {
    volatile int mode, vol_l, vol_r, clear;  /* the game's settings for core 0 (kesSndHSynSetEffectAttr) */
    short mem[REV_SIZE];
    short down[2][64], up[2][64];
    unsigned int cycle, pos;
} rev;

static int rev_clamp(int v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : v; }
static int rev_filter(const short *ring, unsigned int pos)
{
    int k, acc = ring[(pos - 19) & 63] * 16384;
    for (k = 0; k < 10; k++)
        acc += rev_fir[k] * (ring[(pos - 19 - (2 * k + 1)) & 63] + ring[(pos - 19 + (2 * k + 1)) & 63]);
    return acc;
}
#define RMUL(a, b) ((int)(a) * (int)(b) >> 15)
#define RV(i) ((short)studio_b[i])
#define RM(off) rev.mem[(base + (unsigned int)(off)) % REV_SIZE]
#define RA(i) ((unsigned int)studio_b[i] << 2)

/* one output sample: the effect unit's input (the voices sent to it), and its output, already at its return
   volume, added to the mix */
static void reverb(const int *wet, int *out)
{
    unsigned int r = rev.cycle & 1, base = (rev.cycle >> 1) % REV_SIZE, pos = rev.pos;
    int in, same, diff, o, a1, a2, s1, s2;
    rev.down[0][pos] = (short)rev_clamp(wet[0]);
    rev.down[1][pos] = (short)rev_clamp(wet[1]);
    in = RMUL(RV(r ? vRIN : vLIN), rev_filter(rev.down[r], pos) >> 15);
    {
        unsigned int same_dst = RA(r ? mRSAME : mLSAME), diff_dst = RA(r ? mRDIFF : mLDIFF);
        int sp = RM(same_dst + REV_SIZE - 1), dp = RM(diff_dst + REV_SIZE - 1);
        same = RMUL(RV(vIIR), in + RMUL(RV(vWALL), RM(RA(r ? dRSAME : dLSAME))) - sp) + sp;
        diff = RMUL(RV(vIIR), in + RMUL(RV(vWALL), RM(RA(r ? dLDIFF : dRDIFF))) - dp) + dp;
        o = RMUL(RV(vCOMB1), RM(RA(r ? mRCOMB1 : mLCOMB1))) + RMUL(RV(vCOMB2), RM(RA(r ? mRCOMB2 : mLCOMB2)))
          + RMUL(RV(vCOMB3), RM(RA(r ? mRCOMB3 : mLCOMB3))) + RMUL(RV(vCOMB4), RM(RA(r ? mRCOMB4 : mLCOMB4)));
        s1 = RM(RA(r ? mRAPF1 : mLAPF1) + REV_SIZE - RA(dAPF1));
        a1 = o - RMUL(RV(vAPF1), s1);
        o = s1 + RMUL(RV(vAPF1), a1);
        s2 = RM(RA(r ? mRAPF2 : mLAPF2) + REV_SIZE - RA(dAPF2));
        a2 = o - RMUL(RV(vAPF2), s2);
        o = s2 + RMUL(RV(vAPF2), a2);
        RM(same_dst) = (short)rev_clamp(same);
        RM(diff_dst) = (short)rev_clamp(diff);
        RM(RA(r ? mRAPF1 : mLAPF1)) = (short)rev_clamp(a1);
        RM(RA(r ? mRAPF2 : mLAPF2)) = (short)rev_clamp(a2);
    }
    rev.up[r][pos] = (short)rev_clamp(o);
    rev.up[r ^ 1][pos] = 0;
    out[0] += RMUL(rev_clamp(rev_filter(rev.up[0], pos) >> 14), rev.vol_l);
    out[1] += RMUL(rev_clamp(rev_filter(rev.up[1], pos) >> 14), rev.vol_r);
    rev.pos = (pos + 1) & 63;
    if (++rev.cycle >= 2u * REV_SIZE)
        rev.cycle = 0;
}

static void mix_reverb(int *out, const int *wet, int frames)
{
    int f;
    if (rev.clear) {                     /* a mode set with "clear the work area" */
        rev.clear = 0;
        memset(rev.mem, 0, sizeof rev.mem);
        memset(rev.down, 0, sizeof rev.down);
        memset(rev.up, 0, sizeof rev.up);
    }
    if (rev.mode != 3)
        return;
    for (f = 0; f < frames; f++)
        reverb(wet + f * 2, out + f * 2);
}

/* The effect settings, as the game's driver hands them to the synthesizer: the core, the mode (0 off, 1 room, 2
   to 4 studio A to C, 5 hall, 6 space, 7 echo, 8 delay, 9 pipe; 0x100 clears the unit's memory), the mode's depth
   (which the synthesizer's own volume words then replace), delay and feedback (echo and delay only), and the
   unit's return volume, left and right. */
int kesSndHSynSetEffectAttr(int wait, void *attr)
{
    const struct { int core, mode; short depth_l, depth_r; int delay, feedback; short vol_l, vol_r; } *a = attr;
    (void)wait;
    if (!a || a->core != 0)              /* core 1's unit: the game turns it off */
        return 0;
    if ((a->mode & 15) != 3 && (a->mode & 15) != 0)
        dw2_log("snd: an effect mode other than studio B is not made (played without reverb)", 0);
    rev.vol_l = a->vol_l;
    rev.vol_r = a->vol_r;
    if (a->mode & 0x100)
        rev.clear = 1;
    rev.mode = a->mode & 15;
    return 0;
}

int kesSndInit(int arg) { (void)arg; return 0; }
int kesSndGetRemoteStatus(void) { return 0; }
int kesSndHSynReserveVoice(int wait, int port, int voices_) { (void)wait; (void)port; (void)voices_; return 0; }
int kesSndHSynSetOutputMode(int wait, int mode) { (void)wait; mono_out = mode != 0; return 0; }

/* The SPU's set-up is fixed here (native plan, Step 8): both cores mix dry and through the effect unit, the
   reverb as kesSndHSynSetEffectAttr sets it, the master volume at full until the game sets it. The game's two
   lists of libsd register writes (kesSndSdProcBatch) are not sent on the PC: InitSnd's (that set-up, said above)
   is left out, and kSndWrapSetMasterVolume (legacy slot_C11) sets core 1's master volume, the volume of
   everything here, by this call. */
void dw2_snd_master_volume(int volume)
{
    volume &= 0x7fff;
    master_l = master_r = volume > 0x3fff ? 0x3fff : volume;
}

int kesSndSdProcBatch(int wait, void *cmds, unsigned int n) { (void)wait; (void)cmds; (void)n; return 0; }

int kesSndProcessBatch(int wait, unsigned int n, unsigned int *cmds)
{
    unsigned int i;
    (void)wait;
    for (i = 0; i < n; i++)
        push(OP_WORD, cmds[i], 0, 0, 0);
    return 0;
}

int kesSndHSynChProgram(int wait, int port, int ch, int prog) { (void)wait; (void)ch; push(OP_DIRECT_PROGRAM, (unsigned int)port, (unsigned int)(prog & 0xff), 0, 0); return 0; }
int kesSndHSynChVolume(int wait, int port, int ch, int vol) { (void)wait; (void)ch; push(OP_DIRECT_VOLUME, (unsigned int)port, (unsigned int)(vol & 0xff), 0, 0); return 0; }
int kesSndHSynChNoteOn(int wait, int port, int ch, int note, int vel) { (void)wait; (void)ch; push(OP_DIRECT_ON, (unsigned int)port, (unsigned int)(note & 0x7f), (unsigned int)(vel & 0x7f), 0); return 0; }
int kesSndHSynChNoteOff(int wait, int port, int ch, int note) { (void)wait; (void)ch; push(OP_DIRECT_OFF, (unsigned int)port, (unsigned int)(note & 0x7f), 0, 0); return 0; }
int kesSndHSynAllSoundOff(int wait, int port) { (void)wait; push(OP_ALL_OFF, (unsigned int)port, 0, 0, 0); return 0; }
int kesSndHSynSetVolume(int wait, int port, int vol) { (void)wait; push(OP_PORT_VOLUME, (unsigned int)port, (unsigned int)vol, 0, 0); return 0; }

/* the port's channel status (16 bytes): the first byte is nonzero while a note of the port sounds (character
   select waits on it for the officer's voice line to end) */
int kesSndHSynGetChStat(int wait, int port, void *stat)
{
    int i, on = 0;
    (void)wait;
    for (i = 0; i < VOICES; i++)
        if (voices[i].active && voices[i].port == (port & 15) && voices[i].released != 2)
            on = 1;
    if (ring_read != ring_reserve)
        on = 1;                           /* a note on the way is a note that sounds */
    if (stat) {
        unsigned char *s = (unsigned char *)stat;
        for (i = 0; i < 16; i++) s[i] = 0;
        s[0] = (unsigned char)on;
    }
    return 0;
}

/* another disc's voices (cdvd.c): while they are chosen, the tables the game finds a bank through are that disc's
   and the bank is in that disc's LINKDATA */
extern int dw2_voice_src;
int dw2_voice_read(unsigned int sector, unsigned int count, unsigned char *out);

static int bank_read(unsigned int base, unsigned int sector, unsigned int count, unsigned char *out)
{
    return dw2_voice_src ? dw2_voice_read(sector, count, out) : dw2_disc_read(base + sector, count, out);
}

/* kesSndLoadToMem(wait, 0, LINKDATA's sector, sector, IOP address, sectors): an HD into IOP memory */
int kesSndLoadToMem(int wait, unsigned int flags, unsigned int base, int sector, unsigned int iop, int count)
{
    (void)wait;
    unsigned char *to;
    if ((flags & 3) || count <= 0 || count > 512)
        return 0;
    drain();
    if ((to = block_load(hd_blocks, iop, (unsigned int)count * 2048)) != 0)
        bank_read(base, (unsigned int)sector, (unsigned int)count, to);
    return 0;
}

/* kesSndLoadVoice(wait, 0, LINKDATA's sector, sector, SPU address, bytes): a BD into SPU memory */
int kesSndLoadVoice(int wait, unsigned int flags, unsigned int base, int sector, unsigned int spu, int bytes)
{
    static unsigned char tmp[2048];
    unsigned int done = 0, n = (unsigned int)bytes;
    (void)wait;
    unsigned char *to;
    if ((flags & 3) || n > (2u << 20))
        return 0;
    drain();
    if (!(to = block_load(bd_blocks, spu, n)))
        return 0;
    while (done < n) {
        unsigned int k = n - done > 2048 ? 2048 : n - done, j;
        if (bank_read(base, (unsigned int)sector + done / 2048, 1, tmp))
            break;
        for (j = 0; j < k; j++)
            to[done + j] = tmp[j];
        done += k;
    }
    {   /* its bytes are all there now: what was decoded from the block before is old (pcm_sample) */
        unsigned int at;
        snd_block *b = (snd_block *)block_at(bd_blocks, spu, &at);
        if (b)
            b->gen = ++block_gen;
    }
    return 0;
}

/* kesSndHSynLoad(wait, port, BD's SPU address, HD's IOP address, 0, port volume, voices) */
int kesSndHSynLoad(int wait, int port, unsigned int bd, unsigned int hd, int c, int volume, int nvoices)
{
    snd_port *p = &ports[port & 15];
    (void)wait; (void)c;
    drain();
    p->bd = bd;
    p->hd = hd;
    p->volume = volume & 0xff;
    p->voices = nvoices & 0xff;
    {
        unsigned int at;
        p->loaded = block_at(hd_blocks, hd, &at) != 0;
    }
    return 0;
}

/* Bank handles (native plan, Step 8). On the PC, 045_msnd's LoadBankData does not load into IOP and SPU memory it
   laid out: it loads bank `slot` of the set (bankData's index) here and binds ports to the handle it gets back.
   The HD and BD are kept as blocks named by the handle's places: an HD a megabyte apart from the next, the BDs of
   a set back to back in load order, as the game packed them in sound memory, so that a sample whose bytes run past
   its BD's end goes on into the BD loaded next to it (pcm_sample). The handle is slot + 1; 0 or less: no bank. */
#define BANK_SLOTS 7
#define BANK_HD(slot) (0x01000000u + (unsigned int)(slot) * 0x100000u)
#define BANK_BD0 0x10000000u
static struct { unsigned int bd, bd_len; } bank_slot[BANK_SLOTS];

int dw2_snd_bank_load(int slot, unsigned int base, unsigned int hd_sector, unsigned int hd_sectors,
                      unsigned int bd_sector, unsigned int bd_bytes)
{
    if (slot < 0 || slot >= BANK_SLOTS)
        return 0;
    bank_slot[slot].bd = slot ? bank_slot[slot - 1].bd + bank_slot[slot - 1].bd_len : BANK_BD0;
    bank_slot[slot].bd_len = bd_bytes;
    kesSndLoadToMem(1, 0, base, (int)hd_sector, BANK_HD(slot), (int)hd_sectors);
    kesSndLoadVoice(1, 0, base, (int)bd_sector, bank_slot[slot].bd, (int)bd_bytes);
    return slot + 1;
}

/* a port plays bank `handle` (dw2_snd_bank_load) at its load volume, with at most nvoices voices */
void dw2_snd_bank_bind(int port, int handle, int volume, int nvoices)
{
    if (handle >= 1 && handle <= BANK_SLOTS)
        kesSndHSynLoad(1, port, bank_slot[handle - 1].bd, BANK_HD(handle - 1), 0, volume, nvoices);
}

/* ---------------------------------------------------------------- a movie's sound track (movie.c)

   The movie player decodes its sound as it reads the file and queues it here, at the track's own rate; the mixer
   plays it at the stream volume (koeiAdsSetVolume: msPlayMovie sets it for the movie). */
#define MOVIE_RING (1u << 18)              /* stereo frames: almost 6 s at 44.1 kHz */
static struct {
    short *buf;                            /* MOVIE_RING frames, left and right */
    volatile unsigned int w, r;            /* written by the game thread, read by the mixer */
    unsigned int frac;                     /* 16.16 position between r and r + 1 */
    volatile int rate;                     /* 0: no movie */
} movie_snd;

void dw2_audio_movie(int rate)
{
    if (!movie_snd.buf)
        movie_snd.buf = dw2_big_alloc(MOVIE_RING * 2 * sizeof(short));
    movie_snd.rate = 0;
    __sync_synchronize();
    movie_snd.w = movie_snd.r = 0;
    movie_snd.frac = 0;
    __sync_synchronize();
    movie_snd.rate = rate;
}

unsigned int dw2_audio_movie_queued(void) { return (movie_snd.w - movie_snd.r) & (MOVIE_RING - 1); }

void dw2_audio_movie_push(const short *lr, int frames)
{
    int i;
    if (!movie_snd.buf || !movie_snd.rate)
        return;
    for (i = 0; i < frames; i++) {
        unsigned int w = movie_snd.w;
        if (((w + 1) & (MOVIE_RING - 1)) == movie_snd.r)
            return;                        /* full: the player read far ahead of the picture */
        movie_snd.buf[w * 2] = lr[i * 2];
        movie_snd.buf[w * 2 + 1] = lr[i * 2 + 1];
        __sync_synchronize();
        movie_snd.w = (w + 1) & (MOVIE_RING - 1);
    }
}

static void mix_movie(int *out, int frames)
{
    int rate = movie_snd.rate, f;
    unsigned int vol = req_volume, v = vol & 0x7fff, step;
    int mono = (vol & 0x8000) != 0, gain = (int)(v * 4096 / 0x3fff);
    if (!rate || !movie_snd.buf)
        return;
    if (gain > 8192) gain = 8192;
    step = (unsigned int)(((long long)rate << 16) / OUT_RATE);
    for (f = 0; f < frames; f++) {
        unsigned int r = movie_snd.r, have = (movie_snd.w - r) & (MOVIE_RING - 1), n;
        const short *a, *b;
        int l, rr;
        if (have < 2)
            return;                        /* nothing queued yet (or the track ended): silence */
        a = movie_snd.buf + r * 2;
        b = movie_snd.buf + ((r + 1) & (MOVIE_RING - 1)) * 2;
        l = a[0] + (int)(((long long)(b[0] - a[0]) * movie_snd.frac) >> 16);
        rr = a[1] + (int)(((long long)(b[1] - a[1]) * movie_snd.frac) >> 16);
        if (mono)
            l = rr = (l + rr) / 2;
        out[f * 2] += l * gain >> 12;
        out[f * 2 + 1] += rr * gain >> 12;
        movie_snd.frac += step;
        n = movie_snd.frac >> 16;
        movie_snd.frac &= 0xffff;
        if (n >= have)
            n = have - 1;
        movie_snd.r = (r + n) & (MOVIE_RING - 1);
    }
}

/* ---------------------------------------------------------------- output */

/* DW2_AUDIOSTAT=1: every five seconds of output, its level (peak and RMS of full scale, in percent), how many
   samples the mix had beyond full scale before it was limited, the voices sounding at the end, the master volume */
static void meter(const short *out, const int *mix, int frames)
{
    static int on = -1, peak, count, clipped;
    static double sum;
    int f, i, active = 0;
    char line[160];
    int snprintf(char *, unsigned int, const char *, ...);
    if (on < 0)
        on = getenv("DW2_AUDIOSTAT") != 0;
    if (!on)
        return;
    for (f = 0; f < frames * 2; f++) {
        int a = out[f] < 0 ? -out[f] : out[f];
        if (a > peak) peak = a;
        sum += (double)out[f] * out[f];
        if (mix[f] > 32767 || mix[f] < -32768) clipped++;
    }
    count += frames;
    if (count < OUT_RATE * 5)
        return;
    for (i = 0; i < VOICES; i++)
        active += voices[i].active;
    {
        double ms = sum / (count * 2.0), r = 0;
        int k;
        for (r = ms > 1 ? ms / 2 : 1, k = 0; k < 30; k++)      /* a square root without the library */
            r = (r + ms / r) / 2;
        snprintf(line, sizeof line, "peak %d%% rms %d.%d%% clipped %d voices %d master %d/%d music volume %x",
                 peak * 100 / 32768, (int)(r * 100 / 32768), (int)(r * 1000 / 32768) % 10, clipped, active,
                 master_l, master_r, (unsigned int)req_volume);
    }
    dw2_log("audio: ", line);
    peak = count = clipped = 0;
    sum = 0;
}

void dw2_audio_render(short *out, int frames)
{
    static int mix[2 * 4096], wet[2 * 4096];
    int f, done = 0;
    while (done < frames) {
        int n = frames - done > 4096 ? 4096 : frames - done;
        for (f = 0; f < n * 2; f++)
            mix[f] = wet[f] = 0;
        {   /* DW2_REVERB=off: no reverb; DW2_REVERB=only: the effect unit's output alone (to hear or measure it) */
            static int how = -1;
            if (how < 0) {
                const char *e = getenv("DW2_REVERB");
                how = !e ? 0 : e[0] == 'o' && e[1] == 'f' ? 1 : e[0] == 'o' && e[1] == 'n' ? 2 : 0;
            }
            mix_bgm(mix, n);
            mix_voices(mix, wet, n);
            if (how == 2)
                for (f = 0; f < n * 2; f++)
                    mix[f] = 0;
            if (how != 1)
                mix_reverb(mix, wet, n);
        }
        mix_movie(mix, n);
        {
            int ml = master_l, mr = master_r;
            for (f = 0; f < n * 2; f++) {
                int s = (int)(((long long)mix[f] * ((f & 1) ? mr : ml)) >> 14);
                out[done * 2 + f] = (short)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
            }
        }
        meter(out + done * 2, mix, n);
        done += n;
    }
    {   /* DW2_WAVOUT=file: what a host plays, written there as it is made (48 kHz stereo; to look at the sound) */
        static int fd = -2;
        if (fd == -2) {
            const char *p = getenv("DW2_WAVOUT");
            static const unsigned char hdr[44] = {
                'R', 'I', 'F', 'F', 0xff, 0xff, 0xff, 0x7f, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0,
                1, 0, 2, 0, 0x80, 0xbb, 0, 0, 0x00, 0xee, 0x02, 0, 4, 0, 16, 0,
                'd', 'a', 't', 'a', 0xdb, 0xff, 0xff, 0x7f };
            fd = p ? open(p, 0x241, 0644) : -1;
            if (fd >= 0)
                write(fd, hdr, 44);
        }
        if (fd >= 0)
            write(fd, out, (unsigned int)frames * 4);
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
        if (p) {                         /* (DW2_WAV keeps the host from playing it: koeiAdsInit) */
            static const unsigned char hdr[44] = {
                'R', 'I', 'F', 'F', 0xff, 0xff, 0xff, 0x7f, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0,
                1, 0, 2, 0, 0x80, 0xbb, 0, 0, 0x00, 0xee, 0x02, 0, 4, 0, 16, 0,
                'd', 'a', 't', 'a', 0xdb, 0xff, 0xff, 0x7f };
            wav_fd = open(p, 0x241, 0644);
            if (wav_fd >= 0)
            {
                write(wav_fd, hdr, 44);
                output_on = 1;
            }
        } else if (getenv("DW2_LOCKSTEP")) {
            /* lockstep without DW2_WAV: the sound is made a tick at a time here and thrown away, never by the
               host's clock: character select waits for a voice line to end (kesSndHSynGetChStat), and with
               the host pulling samples in real time its screen changes landed a few ticks apart from run to run */
            wav_fd = -3;
            output_on = 1;
        }
    }
    if (wav_fd == -1)
        return;
    dw2_audio_render(buf, 800);          /* 48000 / 60 (the buffer's size; a PAL tick is 960 samples) */
    if (wav_fd >= 0)
        write(wav_fd, buf, sizeof buf);
}

int koeiAdsInit(int arg)
{
    static int started;
    (void)arg;
    if (!started && dw2_host && dw2_host->version >= 2 && dw2_host->audio_start && !getenv("DW2_WAV") &&
        !getenv("DW2_LOCKSTEP")) {             /* (lockstep: made at the vertical blank, dw2_audio_tick) */
        started = 1;
        output_on = 1;
        dw2_host->audio_start(OUT_RATE, dw2_audio_render);
    }
    return 0;
}
