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
void dw2_log(const char *a, const char *b);
void *dw2_big_alloc(unsigned int size);
void _exit(int status);

static int disc_fd = -1;
static int raw_sectors;                  /* 1: 2352-byte sectors, 0: 2048-byte sectors */
static unsigned int disc_sectors;

static int upper(int c) { return c >= 'a' && c <= 'z' ? c - 32 : c; }

static void disc_open(void)
{
    const char *path = getenv("DW2_GAMEFILES");
    long size;
    if (disc_fd >= 0)
        return;
    if (!path)
        path = "gamefiles/us/disc.bin";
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
    if (read_sector(16, sec) || sec[0] != 1)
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
            if (read_sector(dir_lsn + off / 2048, sec))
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
int sceCdReadClock(unsigned char *clock) { int i; for (i = 0; i < 8; i++) clock[i] = 0; clock[0] = 1; return 1; }

int sceCdSearchFile(dw2_cdl_file *file, const char *name)
{
    unsigned int lsn, size;
    int i;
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
        if (read_sector(lsn + off / 2048, sec))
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
    if (!getenv("DW2_GAMEFILES") && open("gamefiles/us/disc.bin", 0) < 0)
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
