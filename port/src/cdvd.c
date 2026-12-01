/* port/src/cdvd.c: the game's disc access on the user's own disc image (PC build only).

   The game files folder holds the user's copy of the disc (BUILD_PLAN.md phase 4): DW2_GAMEFILES names a raw
   2352-byte-sector image (.bin) or a 2048-byte-sector image (.iso); the default is gamefiles/us/disc.bin. Sector
   reads return the 2048-byte Mode 2 Form 1 payload, so sector numbers are the PS2's own: the game addresses
   LINKDATA.BNS and BGM.BNS by sector after finding them with sceCdSearchFile. ISO 9660 lookups serve
   sceCdSearchFile and the sceOpen/sceRead file calls for "cdrom0:" paths. Reads complete at once. */
typedef unsigned int dw2_size_t;
int open(const char *path, int flags, ...);
long pread(int fd, void *buf, dw2_size_t n, long offset);
long lseek(int fd, long off, int whence);
int close(int fd);
long read(int fd, void *buf, dw2_size_t n);
long write(int fd, const void *buf, dw2_size_t n);
char *getenv(const char *name);
int snprintf(char *out, dw2_size_t size, const char *format, ...);
void dw2_log(const char *a, const char *b);
#include "region.h"
#include "dw2_regions.h"
void *dw2_big_alloc(unsigned int size);
void _exit(int status);

static int disc_fd = -1;
static int raw_sectors;                  /* 1: 2352-byte sectors, 0: 2048-byte sectors */
static unsigned int disc_sectors;

static int upper(int c) { return c >= 'a' && c <= 'z' ? c - 32 : c; }
static int read_sector(unsigned int lsn, unsigned char *out);
/* the image the ISO 9660 lookups read: the disc, or for a moment the mod disc (mod_find) */
static int (*iso_rs)(unsigned int lsn, unsigned char *out) = read_sector;

/* which release this image is (the host checks it against the disc it found) */
int dw2_image_region = DW2_REGION;
int dw2_image_pal = DW2_PAL;             /* 1: this image keeps a European release's 50 ticks a second */

/* without DW2_GAMEFILES (the host always sets it): gamefiles/<region>/disc.bin */
static const char *default_disc(void)
{
    static char path[40];
    snprintf(path, sizeof path, "gamefiles/%s/disc.bin", dw2_regions[DW2_REGION].key);
    return path;
}

static void disc_open(void)
{
    const char *path = getenv("DW2_GAMEFILES");
    long size;
    if (disc_fd >= 0)
        return;
    if (!path)
        path = default_disc();
    disc_fd = open(path, 0);
    if (disc_fd < 0) {
        dw2_log("game files not found: put your disc image at ", path);
        _exit(6);
    }
    size = lseek(disc_fd, 0, 2);
    raw_sectors = (size % 2352) == 0 && (size % 2048) != 0 ? 1 : ((size % 2352) == 0 && size > 0);
    disc_sectors = (unsigned int)(size / (raw_sectors ? 2352 : 2048));
}

/* One 2048-byte sector. Returns 0 on success. */
static int read_sector(unsigned int lsn, unsigned char *out)
{
    disc_open();
    if (lsn >= disc_sectors)
        return -1;
    if (raw_sectors)
        return pread(disc_fd, out, 2048, (long)lsn * 2352 + 24) == 2048 ? 0 : -1;
    return pread(disc_fd, out, 2048, (long)lsn * 2048) == 2048 ? 0 : -1;
}

/* count 2048-byte sectors from lsn: for the music stream (audio.c), which reads on its own thread (pread) */
int dw2_disc_read(unsigned int lsn, unsigned int count, unsigned char *out)
{
    while (count--) {
        if (read_sector(lsn++, out))
            return -1;
        out += 2048;
    }
    return 0;
}

static unsigned int le32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }

/* ISO 9660 lookup of a path such as "\\DATA\\SCENE.SDF;1". Returns 0 and the extent and size when found. */
static int iso_find(const char *path, unsigned int *lsn, unsigned int *size)
{
    unsigned char sec[2048];
    unsigned int dir_lsn, dir_size;
    const char *p = path;
    if (iso_rs(16, sec) || sec[0] != 1)
        return -1;
    dir_lsn = le32(sec + 156 + 2);
    dir_size = le32(sec + 156 + 10);
    while (*p == '\\' || *p == '/')
        p++;
    for (;;) {
        char want[64];
        int n = 0, found = 0, last;
        unsigned int off;
        while (*p && *p != '\\' && *p != '/' && n < 63)
            want[n++] = (char)upper(*p++);
        want[n] = 0;
        last = !*p;
        for (off = 0; off < dir_size && !found; off += 2048) {
            unsigned int i = 0;
            if (iso_rs(dir_lsn + off / 2048, sec))
                return -1;
            while (i < 2048 && sec[i]) {
                unsigned char len = sec[i], nl = sec[i + 32];
                char name[64];
                int k, w;
                for (k = 0; k < nl && k < 63; k++)
                    name[k] = (char)upper(sec[i + 33 + k]);
                name[k] = 0;
                /* compare with and without the ";1" version suffix */
                for (w = 0; want[w] && want[w] == name[w]; w++)
                    ;
                if (!want[w] && (!name[w] || name[w] == ';')) {
                    dir_lsn = le32(sec + i + 2);
                    dir_size = le32(sec + i + 10);
                    found = 1;
                    break;
                }
                for (w = 0; name[w] && name[w] != ';' && want[w] == name[w]; w++)
                    ;
                if (name[w] == ';' && want[w] == ';') {
                    dir_lsn = le32(sec + i + 2);
                    dir_size = le32(sec + i + 10);
                    found = 1;
                    break;
                }
                i += len;
            }
        }
        if (!found)
            return -1;
        if (last) {
            *lsn = dir_lsn;
            *size = dir_size;
            return 0;
        }
        while (*p == '\\' || *p == '/')
            p++;
    }
}

/* ---------------------------------------------------------------- libcdvd */

typedef struct { unsigned int lsn, size; char name[16]; unsigned char date[8]; } dw2_cdl_file;

int sceCdInit(int mode) { (void)mode; disc_open(); return 1; }
int sceCdDiskReady(int mode) { (void)mode; return 2; }       /* SCECdComplete */
int sceCdSync(int mode) { (void)mode; return 0; }            /* done */
int sceCdGetError(void) { return 0; }
int sceCdBreak(void) { return 1; }
int sceCdSeek(unsigned int lsn) { (void)lsn; return 1; }
/* The drive's clock: status, second, minute, hour, a pad byte, day, month, year, each in BCD, Japanese time as
   the PS2 keeps it. The game seeds rand() from it before the attract opening (StartOpening). */
struct dw2_ts { long tv_sec, tv_nsec; };
int clock_gettime(int clock, struct dw2_ts *ts);
int sceCdReadClock(unsigned char *clock)
{
    struct dw2_ts ts = { 0, 0 };
    long long t, days;
    unsigned int z, era, doe, yoe, doy, mp, d, m, y, sod;
#define BCD(v) (unsigned char)((((v) / 10) << 4) | ((v) % 10))
    clock_gettime(0, &ts);                              /* CLOCK_REALTIME */
    t = (long long)ts.tv_sec + 9 * 3600;
    days = t / 86400;
    sod = (unsigned int)(t % 86400);
    z = (unsigned int)days + 719468u;                   /* days to a civil date */
    era = z / 146097u;
    doe = z - era * 146097u;
    yoe = (doe - doe / 1460u + doe / 36524u - doe / 146096u) / 365u;
    doy = doe - (365u * yoe + yoe / 4u - yoe / 100u);
    mp = (5u * doy + 2u) / 153u;
    d = doy - (153u * mp + 2u) / 5u + 1u;
    m = mp < 10u ? mp + 3u : mp - 9u;
    y = yoe + era * 400u + (m <= 2u);
    clock[0] = 0;
    clock[1] = BCD(sod % 60u);
    clock[2] = BCD(sod / 60u % 60u);
    clock[3] = BCD(sod / 3600u);
    clock[4] = 0;
    clock[5] = BCD(d);
    clock[6] = BCD(m);
    clock[7] = BCD(y % 100u);
#undef BCD
    return 1;
}

void dw2_voice_poll(void);

int sceCdSearchFile(dw2_cdl_file *file, const char *name)
{
    unsigned int lsn, size;
    int i;
    dw2_voice_poll();                    /* (the sound start-up looks its files up before it lays out a bank) */
    if (iso_find(name, &lsn, &size))
        return 0;
    file->lsn = lsn;
    file->size = size;
    for (i = 0; i < 15 && name[i]; i++)
        file->name[i] = name[i];
    file->name[i] = 0;
    return 1;
}

static void trace_read(unsigned int lsn, unsigned int sectors, const unsigned char *b)
{
    static int on = -1;
    char line[96];
    static const char hx[] = "0123456789abcdef";
    int k, n = 0;
    if (on < 0) {
        const char *t = getenv("DW2_TRACE");
        on = 0;
        for (; t && *t; t++)
            if (t[0] == 'c' && t[1] == 'd')
                on = 1;
    }
    if (!on)
        return;
    for (k = 7; k >= 0; k--) line[n++] = hx[(lsn >> (k * 4)) & 15];
    line[n++] = ' ';
    for (k = 3; k >= 0; k--) line[n++] = hx[(sectors >> (k * 4)) & 15];
    line[n++] = ':';
    for (k = 0; k < 16; k++) { line[n++] = ' '; line[n++] = hx[b[k] >> 4]; line[n++] = hx[b[k] & 15]; }
    line[n] = 0;
    dw2_log("cd read ", line);
}

int sceCdRead(unsigned int lsn, unsigned int sectors, void *buf, void *mode)
{
    unsigned int i;
    (void)mode;
    {
        static const unsigned char z[16];
        unsigned char hdr[16];
        unsigned int k;
        for (k = 0; k < 4; k++) { hdr[k] = (unsigned char)(sectors >> (8 * k)); hdr[4 + k] = (unsigned char)((unsigned int)buf >> (8 * k)); }
        for (k = 8; k < 16; k++) hdr[k] = 0;
        (void)z;
        trace_read(lsn, 0xffff, hdr);   /* entry: sector count and buffer, little-endian */
    }
    disc_open();
    if (lsn >= disc_sectors || sectors > disc_sectors - lsn)
        return 0;
    {
        void dw2_lockstep_read(unsigned int sectors);
        dw2_lockstep_read(sectors);
    }
    if (!raw_sectors) {
        if (pread(disc_fd, buf, sectors * 2048, (long)lsn * 2048) != (long)(sectors * 2048))
            return 0;
    } else {
        /* raw sectors: up to 256 per read, then each 2048-byte payload into place */
        static unsigned char *chunk;           /* outside the emulated RAM (dw2_big_alloc) */
        if (!chunk)
            chunk = dw2_big_alloc(256 * 2352);
        for (i = 0; i < sectors;) {
            unsigned int n = sectors - i > 256 ? 256 : sectors - i, k, j;
            if (pread(disc_fd, chunk, n * 2352, (long)(lsn + i) * 2352) != (long)(n * 2352))
                return 0;
            for (k = 0; k < n; k++) {
                const unsigned char *src = chunk + k * 2352 + 24;
                unsigned char *dst = (unsigned char *)buf + (i + k) * 2048;
                for (j = 0; j < 2048; j++)
                    dst[j] = src[j];
            }
            i += n;
        }
    }
    trace_read(lsn, sectors, (const unsigned char *)buf);
    return 1;
}

/* ---------------------------------------------------------------- fileio ("cdrom0:" paths) */

#define DW2_MAX_FILES 16
static struct { int used; unsigned int lsn, size, pos; } files[DW2_MAX_FILES];

int sceOpen(const char *path, int flags)
{
    unsigned int lsn, size;
    int i;
    (void)flags;
    if (path[0] == 'c' && path[1] == 'd' && path[2] == 'r' && path[3] == 'o' && path[4] == 'm')
        while (*path && *path != ':')
            path++;
    if (*path == ':')
        path++;
    if (iso_find(path, &lsn, &size))
        return -1;
    for (i = 0; i < DW2_MAX_FILES; i++)
        if (!files[i].used) {
            files[i].used = 1;
            files[i].lsn = lsn;
            files[i].size = size;
            files[i].pos = 0;
            return i + 3;
        }
    return -1;
}

int sceClose(int fd)
{
    if (fd >= 3 && fd < 3 + DW2_MAX_FILES)
        files[fd - 3].used = 0;
    return 0;
}

int sceLseek(int fd, int offset, int whence)
{
    int k = fd - 3;
    if (k < 0 || k >= DW2_MAX_FILES || !files[k].used)
        return -1;
    if (whence == 0)
        files[k].pos = (unsigned int)offset;
    else if (whence == 1)
        files[k].pos += (unsigned int)offset;
    else
        files[k].pos = files[k].size + (unsigned int)offset;
    return (int)files[k].pos;
}

int sceRead(int fd, void *buf, int n)
{
    unsigned char sec[2048];
    int k = fd - 3, done = 0;
    if (k < 0 || k >= DW2_MAX_FILES || !files[k].used)
        return -1;
    while (done < n && files[k].pos < files[k].size) {
        unsigned int at = files[k].pos, off = at % 2048, chunk = 2048 - off;
        if (chunk > (unsigned int)(n - done))
            chunk = (unsigned int)(n - done);
        if (chunk > files[k].size - at)
            chunk = files[k].size - at;
        if (read_sector(files[k].lsn + at / 2048, sec))
            break;
        {
            unsigned int i;
            for (i = 0; i < chunk; i++)
                ((unsigned char *)buf)[done + i] = sec[off + i];
        }
        done += (int)chunk;
        files[k].pos += chunk;
    }
    return done;
}

int sceWrite(int fd, const void *buf, int n)
{
    if (fd == 1 || fd == 2)
        return (int)write(fd, buf, (dw2_size_t)n);
    return n;
}

int sceFsReset(void) { return 0; }

/* ---------------------------------------------------------------- VU code from the user's executable

   The VU microprograms are DMA chains in the executable's .vutext and .vudata sections (docs/pc_port/
   vu1_programs.md); they are game code with no source in the tree. The PC link resolves references to them to
   their original EE addresses (aliases.ld, dw2_abs_*), which lie in the emulated RAM below the PC image. At
   start-up those two sections are copied there from the boot executable on the user's disc (BOOT2 in
   SYSTEM.CNF). The chains hold no absolute addresses; the PC image occupies their EE addresses, so they go to the
   top of the emulated RAM instead (EE 0x320000 + k at 0x1f50000 + k, so 0x1f594f0..0x1fff600 for the five
   regions), where pc_link points the references. */

static unsigned int rd32(const unsigned char *p) { return le32(p); }

static int iso_read(unsigned int lsn, unsigned int off, unsigned int n, unsigned char *out)
{
    unsigned char sec[2048];
    while (n) {
        unsigned int at = off % 2048, k = 2048 - at, i;
        if (k > n) k = n;
        if (iso_rs(lsn + off / 2048, sec))
            return -1;
        for (i = 0; i < k; i++)
            out[i] = sec[at + i];
        out += k;
        off += k;
        n -= k;
    }
    return 0;
}

__attribute__((constructor(110))) static void dw2_load_vu_sections(void)
{
    unsigned char buf[2048], sh[40 * 64], names[1024];
    unsigned int lsn, size, shoff, shnum, shstr, i;
    char path[64];
    const char *p;
    int k = 0;
    if (!getenv("DW2_GAMEFILES") && open(default_disc(), 0) < 0)
        return;                                    /* no disc: the game reports it when it starts */
    if (iso_find("SYSTEM.CNF", &lsn, &size) || iso_read(lsn, 0, size < 2047 ? size : 2047, buf))
        return;
    buf[size < 2047 ? size : 2047] = 0;
    for (p = (const char *)buf; *p && !(p[0] == 'B' && p[1] == 'O' && p[2] == 'O' && p[3] == 'T' && p[4] == '2'); p++)
        ;
    while (*p && *p != ':')
        p++;
    if (*p == ':')
        p++;
    while (*p == '\\' || *p == '/')
        p++;
    while (*p && *p != '\r' && *p != '\n' && *p != ';' && k < 60)
        path[k++] = *p++;
    path[k] = 0;
    if (!k || iso_find(path, &lsn, &size) || iso_read(lsn, 0, 52, buf) || rd32(buf) != 0x464c457fu)
        return;
    shoff = rd32(buf + 32);
    shnum = buf[48] | buf[49] << 8;
    shstr = buf[50] | buf[51] << 8;
    if (shnum > 64 || iso_read(lsn, shoff, shnum * 40, sh))
        return;
    if (iso_read(lsn, rd32(sh + shstr * 40 + 16), 1023, names))
        return;
    names[1023] = 0;
    for (i = 0; i < shnum; i++) {
        const unsigned char *s = sh + i * 40;
        const char *nm = (const char *)names + rd32(s);
        unsigned int addr = rd32(s + 12), off = rd32(s + 16), n = rd32(s + 20);
        if ((unsigned int)((const unsigned char *)nm - names) >= 1000)
            continue;
        /* EE addresses 0x320000..0x3d0000 are placed at 0x1f50000 + offset (pc_link.py VU_SECTIONS/VU_RELOCATE) */
        if ((nm[0] == '.' && nm[1] == 'v' && nm[2] == 'u' && (nm[3] == 't' || nm[3] == 'd')) &&
            addr >= 0x00320000u && addr + n <= 0x003d0000u)
            iso_read(lsn, off, n, (unsigned char *)(0x01f50000u + addr - 0x00320000u));
    }
}

/* ---------------------------------------------------------------- a mod disc: other voices, other movies

   DW2_MODFILES (the host sets it when an undub.iso is in the game files folder) names a second image of the game: a
   disc with a mod applied (tools/pc_port/apply_xdelta.py). The UNDUB is the one known: Japanese voices in the US
   game's sound banks, and the eleven character movies with the Japanese sound and English subtitles. The game
   runs from the user's disc as always, whichever release that is; two things can come from the mod disc instead,
   each by a setting of the host's that the option screen's SOUND page changes (the voices as one of the voice
   discs, further down):

     voices (DW2_OPT_VOICE). A bank is found through the twelve tables of 045_msnd (sector in LINKDATA.BNS and
       size, for each bank's HD and BD), and a mod with other banks has other tables in its executable (that is
       all the UNDUB changes in it). So the mod's tables are read from the mod disc's executable and put in place
       of the game's, and while they are there the sound driver reads the banks from the mod disc's LINKDATA
       (audio.c kesSndLoadToMem, kesSndLoadVoice). The game lays its sound memory out from the tables at every
       change of scene (InitSnd), so the change holds from the next scene on. The mod's executable may be another
       release's than the game's (the UNDUB is made from the US disc): its tables are found by its own name
       (dw2_regions.h) and serve when they have the game's shape. The US, European, French and German games have
       the same banks in the same order; Japan has twelve briefing banks where they have twenty-four, so a mod of
       one family gives the other its movies only.
     movies (DW2_OPT_MOVIES). The game keeps each movie's sector and size from its start-up; the movie player
       (movie.c) asks dw2_mod_movie whether the mod disc has that movie and reads it from there. */
#include "dw2_host.h"

static int mod_fd = -2, mod_raw;
static unsigned int mod_sectors;

static int mod_open(void)
{
    const char *path;
    long size;
    if (mod_fd != -2)
        return mod_fd >= 0;
    path = getenv("DW2_MODFILES");
    mod_fd = path ? open(path, 0) : -1;
    if (mod_fd < 0)
        return 0;
    size = lseek(mod_fd, 0, 2);
    mod_raw = (size % 2352) == 0 && (size % 2048) != 0;
    mod_sectors = (unsigned int)(size / (mod_raw ? 2352 : 2048));
    return 1;
}

static int mod_sector(unsigned int lsn, unsigned char *out)
{
    if (!mod_open() || lsn >= mod_sectors)
        return -1;
    if (mod_raw)
        return pread(mod_fd, out, 2048, (long)lsn * 2352 + 24) == 2048 ? 0 : -1;
    return pread(mod_fd, out, 2048, (long)lsn * 2048) == 2048 ? 0 : -1;
}

int dw2_mod_read(unsigned int lsn, unsigned int count, unsigned char *out)
{
    while (count--) {
        if (mod_sector(lsn++, out))
            return -1;
        out += 2048;
    }
    return 0;
}

static int mod_find(const char *name, unsigned int *lsn, unsigned int *size)
{
    int r;
    if (!mod_open())
        return -1;
    iso_rs = mod_sector;
    r = iso_find(name, lsn, size);
    iso_rs = read_sector;
    return r;
}

static int mod_bytes(unsigned int lsn, unsigned int off, unsigned int n, unsigned char *out)
{
    int r;
    iso_rs = mod_sector;
    r = iso_read(lsn, off, n, out);
    iso_rs = read_sector;
    return r;
}

static int host_setting(int which)
{
    return dw2_host && dw2_host->version >= 5 && dw2_host->setting ? dw2_host->setting(which) : 0;
}

/* ---------------------------------------------------------------- voices from another disc

   The game finds a sound bank through the twelve tables of 045_msnd (sector in LINKDATA.BNS and size, for each
   bank's HD and BD). A disc whose tables have the game's shape can lend its voices: its tables are read from its
   executable (found by its own name, at that release's addresses: dw2_regions.h) and put in place of the game's,
   and while they are there the sound driver reads the banks from that disc's LINKDATA (audio.c bank_read). The
   game lays its sound memory out from the tables at every change of scene (InitSnd), so a change holds from the
   next scene on.

   Which discs: the host lists them (dw2_host.h DW2_OPT_VOICE: DW2_VOICE_COUNT, DW2_VOICE_k = "<language>|<path>"),
   one for each language: other releases found beside the game's, and the mod disc. The US, European, French and
   German games have the same banks in the same order (24 briefing banks), each disc in its own language; Japan
   has 12 briefing banks, so its disc and the others cannot lend to each other. The UNDUB is Japanese voices in
   the US layout. A host that names only DW2_MODFILES gets that disc as the one other choice. */
extern unsigned char msCommonHdFile[] __attribute__((weak)), msCommonBdFile[] __attribute__((weak)),
                     msMenuHdFile[] __attribute__((weak)), msMenuBdFile[] __attribute__((weak)),
                     msBriefingHdFile[] __attribute__((weak)), msBriefingBdFile[] __attribute__((weak)),
                     msEnvHdFile[] __attribute__((weak)), msEnvBdFile[] __attribute__((weak)),
                     msFaHdFile[] __attribute__((weak)), msFaBdFile[] __attribute__((weak)),
                     msPlHdFile[] __attribute__((weak)), msPlBdFile[] __attribute__((weak));
#define SND_TABLES DW2_SND_TABLES
#define VOICE_DISCS 6
static unsigned char *snd_game(int k)
{
    unsigned char *t[SND_TABLES] = { msCommonHdFile, msCommonBdFile, msMenuHdFile, msMenuBdFile, msBriefingHdFile,
                                     msBriefingBdFile, msEnvHdFile, msEnvBdFile, msFaHdFile, msFaBdFile, msPlHdFile,
                                     msPlBdFile };
    return t[k];
}
typedef struct {
    char path[300];
    int lang;                            /* 0 Japanese, 1 English, 3 French, 4 German */
    int fd, raw;
    unsigned int sectors, linkdata;      /* its size, and LINKDATA.BNS's first sector on it */
    int state;                           /* 0: not looked at, 1: its tables are read, -1: it cannot lend */
    unsigned char tab[SND_TABLES][448];
} voice_disc;
static voice_disc vd[VOICE_DISCS];       /* vd[0]: the game's own disc (tab: the tables as the image has them) */
static int nvd;                          /* 0: the list is not read yet */
static voice_disc *vd_iso;               /* the disc the ISO 9660 lookups read for a moment (vd_rs) */
int dw2_voice_src;                       /* the disc the voices come from now: 0 the game's own */

static int vd_sector(voice_disc *v, unsigned int lsn, unsigned char *out)
{
    if (v->fd < 0 || lsn >= v->sectors)
        return -1;
    if (v->raw)
        return pread(v->fd, out, 2048, (long)lsn * 2352 + 24) == 2048 ? 0 : -1;
    return pread(v->fd, out, 2048, (long)lsn * 2048) == 2048 ? 0 : -1;
}
static int vd_rs(unsigned int lsn, unsigned char *out) { return vd_sector(vd_iso, lsn, out); }

static int vd_find(voice_disc *v, const char *name, unsigned int *lsn, unsigned int *size)
{
    int r;
    vd_iso = v;
    iso_rs = vd_rs;
    r = iso_find(name, lsn, size);
    iso_rs = read_sector;
    return r;
}

static int vd_bytes(voice_disc *v, unsigned int lsn, unsigned int off, unsigned int n, unsigned char *out)
{
    int r;
    vd_iso = v;
    iso_rs = vd_rs;
    r = iso_read(lsn, off, n, out);
    iso_rs = read_sector;
    return r;
}

/* the banks of the chosen voice disc: `count` sectors from `sector` of its LINKDATA.BNS (audio.c) */
int dw2_voice_read(unsigned int sector, unsigned int count, unsigned char *out)
{
    voice_disc *v = &vd[dw2_voice_src];
    while (count--) {
        if (vd_sector(v, v->linkdata + sector++, out))
            return -1;
        out += 2048;
    }
    return 0;
}

static void voice_list(void)
{
    const char *p = getenv("DW2_VOICE_COUNT");
    char name[16];
    int k, n = 0, i;
    unsigned int e;
    vd[0].lang = DW2_REGION == DW2_REGION_EU ? 1 : DW2_REGION;
    vd[0].state = 1;
    vd[0].fd = -1;
    nvd = 1;
    for (k = 0; k < SND_TABLES; k++)
        if (snd_game(k))
            for (e = 0; e < dw2_snd_bytes(DW2_REGION, k); e++)
                vd[0].tab[k][e] = snd_game(k)[e];
    while (p && *p >= '0' && *p <= '9')
        n = n * 10 + *p++ - '0';
    for (k = 1; k < n && k < VOICE_DISCS; k++) {
        snprintf(name, sizeof name, "DW2_VOICE_%d", k);
        p = getenv(name);
        if (!p || p[1] != '|')
            break;
        vd[nvd].lang = p[0] - '0';
        for (i = 0, p += 2; *p && i < (int)sizeof vd[0].path - 1; i++)
            vd[nvd].path[i] = *p++;
        vd[nvd++].path[i] = 0;
    }
    if (!n && (p = getenv("DW2_MODFILES")) != 0 && DW2_REGION != DW2_REGION_JP) {
        vd[1].lang = 0;                                     /* (a host without the list: the mod disc alone) */
        for (i = 0; *p && i < (int)sizeof vd[0].path - 1; i++)
            vd[1].path[i] = *p++;
        vd[1].path[i] = 0;
        nvd = 2;
    }
}

/* a voice disc's tables: read once, and whether it can lend its voices to this game */
static void voice_tables(voice_disc *v)
{
    unsigned char eh[52], sh[40 * 64];
    unsigned int lsn, size, link_size, shoff, shnum, i;
    long bytes;
    int k, r;
    v->state = -1;
    v->fd = open(v->path, 0);
    if (v->fd < 0)
        return;
    bytes = lseek(v->fd, 0, 2);
    v->raw = (bytes % 2352) == 0 && (bytes % 2048) != 0;
    v->sectors = (unsigned int)(bytes / (v->raw ? 2352 : 2048));
    if (vd_find(v, "LINKDATA.BNS", &v->linkdata, &link_size))
        return;
    for (r = 0; r < DW2_REGIONS && vd_find(v, dw2_regions[r].exe, &lsn, &size); r++)
        ;
    if (r == DW2_REGIONS)
        return;
    for (k = 0; k < SND_TABLES; k++)
        if (!snd_game(k) || dw2_snd_bytes(r, k) != dw2_snd_bytes(DW2_REGION, k)) {
            dw2_log("voices: a disc's sound banks are another game's: ", v->path);
            return;
        }
    if (vd_bytes(v, lsn, 0, 52, eh) || rd32(eh) != 0x464c457fu)
        return;
    shoff = rd32(eh + 32);
    shnum = eh[48] | eh[49] << 8;
    if (!shnum || shnum > 64 || vd_bytes(v, lsn, shoff, shnum * 40, sh))
        return;
    for (k = 0; k < SND_TABLES; k++) {
        unsigned int at = dw2_regions[r].snd[k], n = dw2_snd_bytes(r, k), off = 0, e;
        for (i = 0; i < shnum; i++) {
            const unsigned char *h = sh + i * 40;
            unsigned int type = rd32(h + 4), addr = rd32(h + 12), o = rd32(h + 16), len = rd32(h + 20);
            if (type == 1 && addr && at >= addr && at + n <= addr + len)
                off = o + at - addr;
        }
        if (!off || off + n > size || vd_bytes(v, lsn, off, n, v->tab[k]))
            return;
        for (e = 0; e < n; e += 16) {                       /* every bank inside that disc's LINKDATA */
            unsigned int sec = rd32(v->tab[k] + e), len = rd32(v->tab[k] + e + 4);
            if (len > (64u << 20) || (unsigned long long)sec * 2048 + len > link_size)
                return;
        }
    }
    v->state = 1;
}

/* The discs whose voices can be chosen, the game's own first: each one's place in the host's list (the value of
   DW2_OPT_VOICE) and its language. For the option screen's VOICE row, which offers English and Japanese: a
   French or German game's own disc is not in it (the host gives such a game an English disc's voices when it
   finds one, and its own when not; then there is nothing to choose from here either). */
int dw2_voice_choices(int *index, int *lang, int max)
{
    int k, n = 0, english = 0;
    if (!nvd)
        voice_list();
    for (k = 0; k < nvd; k++) {
        if (!vd[k].state)
            voice_tables(&vd[k]);
        if (vd[k].state > 0 && (vd[k].lang == 1 || vd[k].lang == 2))
            english = 1;
    }
    for (k = 0; k < nvd && n < max; k++) {
        if (vd[k].state > 0 && (vd[k].lang <= 2 || (k == 0 && !english))) {
            index[n] = k;
            lang[n++] = vd[k].lang;
        }
    }
    return n;
}

/* the voice setting as it is now: the tables of the chosen disc (the game thread, between two bank loads) */
void dw2_voice_poll(void)
{
    static const char *const name[5] = { "Japanese", "English", "English", "French", "German" };
    int want, k;
    unsigned int e;
    if (!nvd)
        voice_list();
    if (nvd < 2)
        return;
    want = host_setting(DW2_OPT_VOICE);
    if (want < 0 || want >= nvd)
        want = 0;
    if (want && !vd[want].state)
        voice_tables(&vd[want]);
    if (vd[want].state < 0)
        want = 0;
    if (want == dw2_voice_src)
        return;
    for (k = 0; k < SND_TABLES; k++)
        for (e = 0; e < dw2_snd_bytes(DW2_REGION, k); e++)
            snd_game(k)[e] = vd[want].tab[k][e];
    dw2_voice_src = want;
    dw2_log("voices (from the next scene on): ", want ? name[vd[want].lang > 4 ? 1 : vd[want].lang] : "the disc's own");
}

/* a movie of the disc (its sector) as the mod disc has it, if the user chose the mod's movies and it has that one */
int dw2_mod_movie(unsigned int *lsn, unsigned int *size)
{
    static int ready;
    static unsigned int from[11], to[11], bytes[11];
    int k;
    if (!host_setting(DW2_OPT_MOVIES) || !mod_open())
        return 0;
    if (!ready) {
        ready = 1;
        for (k = 0; k < 11; k++) {
            char name[32];
            unsigned int own, own_size;
            snprintf(name, sizeof name, "MOVIE\\ADDMOV%02d.PSS", k + 1);
            if (!iso_find(name, &own, &own_size) && !mod_find(name, &to[k], &bytes[k]))
                from[k] = own;
        }
    }
    for (k = 0; k < 11; k++)
        if (from[k] && from[k] == *lsn) {
            *lsn = to[k];
            *size = bytes[k];
            return 1;
        }
    return 0;
}
