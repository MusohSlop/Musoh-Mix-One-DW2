/* port/src/movie.c: koeiPlayMovie, the game's movie player (PC build only).

   057_movie's msPlayMovie stops the game's vertical-blank work, sets the 640 x 448 mode and calls koeiPlayMovie
   with the file (its start sector and size, see below), two callbacks (msAbortCallback: non-zero ends the movie, the skip button when skipping is
   allowed; msFrameCallback: once a frame) and the display position. On the PS2 that is Koei's player over Sony's
   libmpeg and the IPU. Here:

     * the file (MOVIE/*.PSS, docs/pc_port/disc_inventory.md 3.5) is read from the disc image as it plays: an
       MPEG-2 program stream of 2048-byte packs, video in stream 0xe0, sound in private stream 1 (0xbd) whose
       payload starts with four bytes (ff a1 00 00) and, in the first packet, an "SShd" header (format 0x10 = SPU
       ADPCM, rate, channels, interleave in bytes) and "SSbd" (the body's size);
     * the video goes picture by picture to port/src/mpeg2.c; every frame it gives back is converted to RGB and
       shown at its time (30 a second from the first frame) through the host's present;
     * the sound is decoded to 16-bit samples and queued for the mixer (audio.c dw2_audio_movie_*), which plays
       it at the movie volume the game set with koeiAdsSetVolume.

   Returns 0 when the movie ran to its end and the abort callback's value when that ended it, as the library's
   player does (src/library/250_playmov readMpeg; main.c skips the movies that follow a skipped one). Without a host window (the headless Linux build) nothing is shown: 0 at once. */
#include "dw2_host.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef void (*dw2_mpeg_out)(const u8 *y, const u8 *cb, const u8 *cr, int w, int h, int stride, void *ctx);
int dw2_mpeg_decode(const u8 *d, unsigned int n, dw2_mpeg_out out, void *ctx);
void dw2_mpeg_flush(dw2_mpeg_out out, void *ctx);
void dw2_mpeg_reset(void);
int dw2_mpeg_rate_code(void);

void *dw2_big_alloc(unsigned int size);
void dw2_log(const char *a, const char *b);
long long dw2_now_us(void);
int dw2_disc_read(unsigned int lsn, unsigned int count, unsigned char *out);
struct dw2_ts { long tv_sec, tv_nsec; };
int nanosleep(const struct dw2_ts *req, struct dw2_ts *rem);
void dw2_vblank_poll(void);                /* platform.c: the vertical blanks due run here too (Step 10.2) */
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
char *getenv(const char *name);
typedef struct { unsigned int lsn, size; char name[16]; unsigned char date[8]; } dw2_cdl_file;
int sceCdSearchFile(dw2_cdl_file *file, const char *name);
int koeiAdsInit(int arg);
void dw2_audio_movie(int rate);
void dw2_audio_movie_push(const short *lr, int frames);
unsigned int dw2_audio_movie_queued(void);
extern volatile int dw2_draw_present_hold;

#define RAW_CAP (96u * 2048u)              /* program stream bytes waiting for the demultiplexer */
#define ES_CAP (6u << 20)                  /* video bytes waiting for the decoder: many pictures */
#define READ_SECTORS 32u

static struct {
    u8 *raw, *es, *rgb;
    u32 raw_len, es_len, es_scan;
    int es_pic;                            /* the bytes before es_scan hold a picture's start code */
    /* sound */
    int a_head_done, a_rate, a_ch;
    u32 a_inter, a_len;
    u8 a_buf[4096];
    struct { int h1, h2; } a_st[2];
    /* showing */
    long long t0;
    unsigned int shown;
    int abort, w, h;
    int (*abort_cb)(void);
    void (*frame_cb)(int);
} V;

/* ---------------------------------------------------------------- sound: SPU ADPCM, `interleave` bytes a channel */

static void adpcm_block(const u8 *b, int ch, short *out, int step)
{
    static const int coef[5][2] = { { 0, 0 }, { 60, 0 }, { 115, -52 }, { 98, -55 }, { 122, -60 } };
    int shift = b[0] & 15, filter = b[0] >> 4, i, h1 = V.a_st[ch].h1, h2 = V.a_st[ch].h2;
    if (filter > 4) filter = 0;
    if (shift > 12) shift = 9;
    for (i = 0; i < 28; i++) {
        int nib = (b[2 + i / 2] >> ((i & 1) * 4)) & 15, s;
        s = ((nib ^ 8) - 8) << 12 >> shift;
        s += (h1 * coef[filter][0] + h2 * coef[filter][1]) >> 6;
        if (s > 32767) s = 32767;
        if (s < -32768) s = -32768;
        out[i * step] = (short)s;
        h2 = h1;
        h1 = s;
    }
    V.a_st[ch].h1 = h1;
    V.a_st[ch].h2 = h2;
}

static void sound_bytes(const u8 *p, u32 n)
{
    static short pcm[2 * 28 * 64];
    while (n) {
        u32 group = V.a_inter * (u32)V.a_ch, take = sizeof V.a_buf - V.a_len;
        if (take > n) take = n;
        __builtin_memcpy(V.a_buf + V.a_len, p, take);
        V.a_len += take;
        p += take;
        n -= take;
        if (!group || group > sizeof V.a_buf || (V.a_inter & 15) || V.a_inter > 64 * 16) {
            V.a_len = 0;                   /* a layout this player does not know: no sound */
            continue;
        }
        while (V.a_len >= group) {
            u32 blocks = V.a_inter / 16, k;
            for (k = 0; k < blocks; k++) {
                adpcm_block(V.a_buf + k * 16, 0, pcm + k * 56, 2);
                if (V.a_ch > 1)
                    adpcm_block(V.a_buf + V.a_inter + k * 16, 1, pcm + k * 56 + 1, 2);
                else {
                    int i;
                    for (i = 0; i < 28; i++) pcm[k * 56 + i * 2 + 1] = pcm[k * 56 + i * 2];
                }
            }
            dw2_audio_movie_push(pcm, (int)blocks * 28);
            V.a_len -= group;
            __builtin_memmove(V.a_buf, V.a_buf + group, V.a_len);
        }
    }
}

static u32 le32(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }

static void sound_packet(const u8 *p, u32 n)
{
    if (n < 4)
        return;
    p += 4;                                /* ff a1 00 00 */
    n -= 4;
    if (!V.a_head_done) {
        if (n >= 8 && p[0] == 'S' && p[1] == 'S' && p[2] == 'h' && p[3] == 'd') {
            u32 hs = le32(p + 4);
            if (hs >= 16 && n >= 8 + hs + 8) {
                u32 fmt = le32(p + 8);
                V.a_rate = (int)le32(p + 12);
                V.a_ch = (int)le32(p + 16);
                V.a_inter = le32(p + 20);
                if (fmt != 0x10 || V.a_ch < 1 || V.a_ch > 2 || V.a_rate < 8000 || V.a_rate > 96000) {
                    dw2_log("movie: a sound format this player does not have; the movie plays silent", 0);
                    V.a_inter = 0;
                } else {
                    dw2_audio_movie(V.a_rate);
                }
                p += 8 + hs + 8;           /* the header, then "SSbd" and its size */
                n -= 8 + hs + 8;
                V.a_head_done = 1;
            }
        }
        if (!V.a_head_done)
            return;
    }
    if (V.a_inter)
        sound_bytes(p, n);
}

/* ---------------------------------------------------------------- pictures */

static void show(const u8 *y, const u8 *cb, const u8 *cr, int w, int h, int stride, void *ctx)
{
    static int tab_ok, rv[256], gu[256], gv[256], bu[256], yy[256];
    u8 *o = V.rgb;
    int i, j, code = dw2_mpeg_rate_code();
    long long due, now, period = code == 4 ? 33367 : code == 3 ? 40000 : code == 2 ? 41667 : code == 1 ? 41708 : 33333;
    (void)ctx;
    if (V.abort)
        return;
    if (!tab_ok) {
        for (i = 0; i < 256; i++) {
            yy[i] = (i - 16) * 298 + 128;
            rv[i] = 409 * (i - 128);
            gu[i] = -100 * (i - 128);
            gv[i] = -208 * (i - 128);
            bu[i] = 516 * (i - 128);
        }
        tab_ok = 1;
    }
    if (w > 720) w = 720;
    if (h > 576) h = 576;
    for (j = 0; j < h; j++) {
        const u8 *py = y + j * stride, *pb = cb + (j / 2) * (stride / 2), *pr = cr + (j / 2) * (stride / 2);
        /* The movies are interlaced video: where the two fields of a frame are of different moments (a dissolve,
           fast motion) alternate lines differ and a progressive screen shows them as a comb. A sample that
           stands out from the lines above and below it in the same direction is such a tooth: it gets the
           (1 2 1) mean of the three. Frames whose fields agree are left as they are. */
        const u8 *pu = j ? py - stride : py, *pd = j + 1 < h ? py + stride : py;
        for (i = 0; i < w; i++) {
            int c = py[i], d1 = pu[i] - c, d2 = pd[i] - c, Y, u = pb[i >> 1], v = pr[i >> 1];
            if (d1 * d2 > 500)
                c = (pu[i] + 2 * c + pd[i] + 2) >> 2;
            Y = yy[c];
            int r = (Y + rv[v]) >> 8, g = (Y + gu[u] + gv[v]) >> 8, b = (Y + bu[u]) >> 8;
            o[0] = (u8)(r < 0 ? 0 : r > 255 ? 255 : r);
            o[1] = (u8)(g < 0 ? 0 : g > 255 ? 255 : g);
            o[2] = (u8)(b < 0 ? 0 : b > 255 ? 255 : b);
            o += 3;
        }
    }
    if (!V.shown)
        V.t0 = dw2_now_us();
    due = V.t0 + (long long)V.shown * period;
    for (;;) {
        now = dw2_now_us();
        if (now >= due)
            break;
        dw2_vblank_poll();
        if (due - now > 1500) {
            struct dw2_ts nap = { 0, 1000000 };
            nanosleep(&nap, 0);
        } else {
            __asm__ volatile("pause");
        }
    }
    if (now - due > 200000)                /* far behind (the window was dragged, a stall): do not race to catch up */
        V.t0 += now - due;
    dw2_host->present(V.rgb, w, h);
    V.shown++;
    V.w = w;
    V.h = h;
    if (V.frame_cb)
        V.frame_cb((int)V.shown);          /* (the library's player passes its frame count) */
    if (V.abort_cb) {
        int r = V.abort_cb();              /* above 0 ends the movie, and is what the player returns */
        if (r > 0)
            V.abort = r;
    }
}

/* give the decoder every whole picture the video bytes hold; `end` when no more bytes will come */
static void pictures(int end)
{
    u32 base = 0, i = V.es_scan;
    while (!V.abort && i + 4 <= V.es_len) {
        const u8 *p = V.es + i;
        if (p[0] || p[1] || p[2] != 1) {
            i++;
            continue;
        }
        if (p[3] == 0x00 || p[3] == 0xb3 || p[3] == 0xb8 || p[3] == 0xb7) {
            if (V.es_pic) {                /* the picture before this start code is whole */
                dw2_mpeg_decode(V.es + base, i - base, show, 0);
                base = i;
                V.es_pic = 0;
            }
            if (p[3] == 0x00)
                V.es_pic = 1;
        }
        i += 4;
    }
    if (end && !V.abort && V.es_pic && V.es_len > base) {
        __builtin_memset(V.es + V.es_len, 0, 16);
        dw2_mpeg_decode(V.es + base, V.es_len - base, show, 0);
        base = V.es_len;
        V.es_pic = 0;
        i = base;
    }
    if (base) {
        __builtin_memmove(V.es, V.es + base, V.es_len - base);
        V.es_len -= base;
        i -= base;
    }
    V.es_scan = i > 3 ? i - 3 : 0;         /* a start code may straddle the end */
    if (V.es_scan > V.es_len) V.es_scan = V.es_len;
}

/* ---------------------------------------------------------------- the program stream */

/* take the whole packets out of raw; what is left stays for the next read */
static void demux(void)
{
    u32 i = 0, n = V.raw_len;
    const u8 *d = V.raw;
    while (i + 6 <= n) {
        u32 len, id;
        if (d[i] || d[i + 1] || d[i + 2] != 1) {
            i++;
            continue;
        }
        id = d[i + 3];
        if (id == 0xba) {                  /* pack header: MPEG-2 (14 bytes and stuffing) or MPEG-1 (12) */
            u32 hl;
            if (i + 14 > n)
                break;
            hl = (d[i + 4] & 0xc0) == 0x40 ? 14 + (d[i + 13] & 7u) : 12;
            i += hl;
            continue;
        }
        if (id == 0xb9) {                  /* program end */
            i = n;
            break;
        }
        if (id < 0xbb) {                   /* a video start code here: not a pack layer unit */
            i += 4;
            continue;
        }
        len = (u32)d[i + 4] << 8 | d[i + 5];
        if (i + 6 + len > n)
            break;
        if ((id == 0xe0 || id == 0xbd) && len >= 3 && (d[i + 6] & 0xc0) == 0x80) {
            u32 hl = 3 + d[i + 8];
            if (hl <= len) {
                const u8 *pay = d + i + 6 + hl;
                u32 pn = len - hl;
                if (id == 0xe0) {
                    if (V.es_len + pn + 32 <= ES_CAP) {
                        __builtin_memcpy(V.es + V.es_len, pay, pn);
                        V.es_len += pn;
                    }
                } else {
                    sound_packet(pay, pn);
                }
            }
        }
        i += 6 + len;
    }
    if (i > n) i = n;
    __builtin_memmove(V.raw, V.raw + i, n - i);
    V.raw_len = n - i;
}

int dw2_mod_movie(unsigned int *lsn, unsigned int *size);                    /* cdvd.c: the mod disc's movies */
int dw2_mod_read(unsigned int lsn, unsigned int count, unsigned char *out);

/* (the two callbacks are pointers: in the 64-bit program the caller must pass them whole, msPlayMovie) */
int koeiPlayMovie(int a0, const char *path, int mode, int a3, int (*abort_cb)(void), void (*frame_cb)(int), int disp_x,
                  int disp_y)
{
    dw2_cdl_file f;
    u32 lsn, left;
    int (*disc)(unsigned int, unsigned int, unsigned char *) = dw2_disc_read;
    (void)a0; (void)mode; (void)a3; (void)disp_x; (void)disp_y;
    if (!dw2_host || !dw2_host->present || getenv("DW2_NOMOVIE"))
        return 0;
    /* The game looks every movie up once at start-up and keeps its start sector and size in sMovieInfo in place
       of the name and mode its data holds: the second and third arguments are those (a sector number is below
       the RAM's first address; a name is not). */
    if ((__UINTPTR_TYPE__)path < 0x00100000u) {
        f.lsn = (u32)(__UINTPTR_TYPE__)path;
        f.size = (u32)mode;
    } else if (!sceCdSearchFile(&f, path)) {
        dw2_log("movie: not on the disc: ", path);
        return 0;
    }
    if (!f.lsn || !f.size)
        return 0;
    {   /* tests: DW2_MOVIETEST=MOVIE\\NAME.PSS plays that movie in place of the first one the game plays */
        static int tested;
        const char *t = getenv("DW2_MOVIETEST");
        dw2_cdl_file g;
        if (t && !tested && sceCdSearchFile(&g, t))
            f = g;
        tested = 1;
    }
    if (dw2_mod_movie(&f.lsn, &f.size))
        disc = dw2_mod_read;               /* the user chose the mod disc's movies, and it has this one */
    if (!V.raw) {
        V.raw = dw2_big_alloc(RAW_CAP + READ_SECTORS * 2048u + 64);
        V.es = dw2_big_alloc(ES_CAP + 64);
        V.rgb = dw2_big_alloc(720 * 576 * 3);
    }
    {
        char line[64];
        snprintf(line, sizeof line, "sector %u, %u bytes", f.lsn, f.size);
        dw2_log("movie: ", line);
    }
    V.raw_len = V.es_len = V.es_scan = 0;
    V.es_pic = 0;
    V.a_head_done = 0;
    V.a_len = 0;
    V.a_inter = 0;
    V.a_st[0].h1 = V.a_st[0].h2 = V.a_st[1].h1 = V.a_st[1].h2 = 0;
    V.shown = 0;
    V.abort = 0;
    V.abort_cb = abort_cb;
    V.frame_cb = frame_cb;
    dw2_mpeg_reset();
    koeiAdsInit(0);                        /* the sound output, if the game has not started it yet */
    dw2_draw_present_hold = 1;               /* the window is the movie's until it ends */
    lsn = f.lsn;
    left = (f.size + 2047) / 2048;
    while (!V.abort) {
        /* read while the decoder has less than a few pictures' worth and the sound queue is not far ahead */
        if (left && V.raw_len <= RAW_CAP && V.es_len < ES_CAP / 2) {
            u32 n = left < READ_SECTORS ? left : READ_SECTORS;
            if (disc(lsn, n, V.raw + V.raw_len))
                break;
            V.raw_len += n * 2048;
            lsn += n;
            left -= n;
            demux();
        }
        pictures(!left);
        if (!left && (V.es_len < 4 || !V.es_pic))
            break;
    }
    if (!V.abort)
        dw2_mpeg_flush(show, 0);
    dw2_audio_movie(0);
    dw2_draw_present_hold = 0;
    {
        char line[64];
        snprintf(line, sizeof line, "%u frames in %u ms%s", V.shown, (unsigned int)((dw2_now_us() - V.t0) / 1000),
                 V.abort ? ", ended by the abort callback" : "");
        dw2_log("movie: ", line);
    }
    return V.abort;
}
