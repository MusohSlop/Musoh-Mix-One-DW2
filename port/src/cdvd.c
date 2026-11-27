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
    for (i = 0; i < sectors; i++)
        if (read_sector(lsn + i, (unsigned char *)buf + i * 2048))
            return 0;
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
