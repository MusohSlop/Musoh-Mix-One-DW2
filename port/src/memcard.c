/* port/src/memcard.c: the PS2 memory card library (libmc) on a folder of files (PC build only).

   Memory card 1 is the folder saves/card1 beside the program (DW2_SAVES names another folder: the Windows host
   names "save folder" there, host_main.c find_saves); there is no card 2.
   A card path maps onto the folder directly: "/BASLUS-20079XXXXXXXX/icon.sys" is
   saves/card1/BASLUS-20079XXXXXXXX/icon.sys. File contents are exactly what the game writes to the card, so a save
   can be copied to and from a real card (or an emulator's card) with any memory card tool.

   Every call finishes at once; sceMcSync then reports it finished, with the call's number and result as libmc
   gives them: GetInfo 0 (formatted; -1 the first time, a newly inserted card), Open a descriptor or -4 (no such
   file), Read and Write the byte count, Seek the new position, GetDir the number of entries (with "." and ".." for
   "dir/ *", as on a card), Mkdir 0 or -4 (it exists), Chdir 0 or -4. */
typedef __SIZE_TYPE__ dw2_size_t;
int open(const char *path, int flags, ...);
int close(int fd);
long read(int fd, void *buf, dw2_size_t n);
long write(int fd, const void *buf, dw2_size_t n);
long lseek(int fd, long off, int whence);
int mkdir(const char *path, unsigned int mode);
int rename(const char *from, const char *to);
void *opendir(const char *path);
void *readdir(void *dir);
int closedir(void *dir);
char *getenv(const char *name);

#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_CREAT 0x40
#define O_TRUNC 0x200

/* libmc function numbers (sceMcSync's cmd) */
enum { MC_GETINFO = 1, MC_OPEN, MC_CLOSE, MC_SEEK, MC_READ, MC_WRITE, MC_MKDIR = 0x0b, MC_CHDIR = 0x0c,
       MC_GETDIR = 0x0d, MC_FORMAT = 0x10 };

static int last_cmd, last_result, seen_card;
static char cwd[2][256] = { "/", "/" };
#define MAX_FILES 8
static int files[MAX_FILES];             /* host descriptor + 1 for each card descriptor */
/* A file opened to be written anew is written as NAME.dw2tmp and put in place of NAME when it is closed: opened
   in place with O_TRUNC, the old save was gone from the moment the game began to save, and a crash or a failed
   write before the close left an empty or partial file (2026-12-20). GetDir does not list these files. */
#define TMP_SUFFIX ".dw2tmp"
static char replaces[MAX_FILES][512];    /* the file a descriptor's temporary file replaces at its close, or "" */

static int done(int cmd, int result)
{
    last_cmd = cmd;
    last_result = result;
    return 0;                            /* the call was accepted */
}

static int n_len(const char *s) { int n = 0; while (s[n]) n++; return n; }

static void append(char *out, int *k, int cap, const char *s)
{
    while (*s && *k < cap - 1)
        out[(*k)++] = *s++;
    out[*k] = 0;
}

static const char *card_root(void)
{
    const char *r = getenv("DW2_SAVES");
    return r ? r : "saves/card1";
}

/* the host path for a card path on port 0 (absolute, or relative to the card's current directory) */
static int host_path(int port, const char *name, char *out, int cap)
{
    int k = 0;
    char p[256];
    int n = 0;
    if (port != 0)
        return -1;
    if (name[0] != '/') {
        append(p, &n, sizeof p, cwd[port]);
        if (n && p[n - 1] != '/')
            append(p, &n, sizeof p, "/");
    }
    append(p, &n, sizeof p, name);
    append(out, &k, cap, card_root());
    if (p[0] != '/')
        append(out, &k, cap, "/");
    append(out, &k, cap, p);
    while (k > 1 && out[k - 1] == '/')
        out[--k] = 0;
    return 0;
}

static void make_card(void)
{
    const char *r = card_root();
    char path[256];
    int k = 0, i;
    /* each folder of the root path in turn */
    for (i = 0; r[i]; i++) {
        path[k++] = r[i];
        path[k] = 0;
        if (r[i + 1] == '/' || r[i + 1] == 0)
            mkdir(path, 0755);
    }
}

int sceMcInit(void) { return 0; }

int sceMcGetInfo(int port, int slot, int *type, int *free_, int *format)
{
    (void)slot;
    if (port != 0) {
        if (type) *type = 0;
        if (free_) *free_ = 0;
        if (format) *format = 0;
        return done(MC_GETINFO, -10);    /* no card */
    }
    make_card();
    if (type) *type = 2;                 /* PS2 memory card */
    if (free_) *free_ = 7000;            /* free clusters (KB): plenty, but no more than an 8 MB card has */
    if (format) *format = 1;
    if (!seen_card) {
        seen_card = 1;
        return done(MC_GETINFO, -1);     /* a newly inserted, formatted card */
    }
    return done(MC_GETINFO, 0);
}

int sceMcSync(int mode, int *cmd, int *result)
{
    (void)mode;
    if (cmd) *cmd = last_cmd;
    if (result) *result = last_result;
    return 1;                            /* finished */
}

int sceMcOpen(int port, int slot, const char *name, int mode)
{
    char path[512];
    int flags, fd, k;
    (void)slot;
    if (host_path(port, name, path, sizeof path))
        return done(MC_OPEN, -10);
    flags = (mode & 3) == 3 ? O_RDWR : (mode & 2) ? O_WRONLY : O_RDONLY;
    if (mode & 0x200)
        flags |= O_CREAT;
    for (k = 0; k < MAX_FILES && files[k]; k++)
        ;
    if (k == MAX_FILES)
        return done(MC_OPEN, -7);        /* too many open files */
    replaces[k][0] = 0;
    if ((mode & 0x200) && (mode & 2)) {
        /* a new save replaces the old file's contents: written beside it, put in its place at the close */
        char tmp[512 + sizeof TMP_SUFFIX];
        int n = 0;
        flags |= O_TRUNC;
        append(tmp, &n, sizeof tmp, path);
        append(tmp, &n, sizeof tmp, TMP_SUFFIX);
        fd = open(tmp, flags, 0644);
        if (fd >= 0) {
            n = 0;
            append(replaces[k], &n, sizeof replaces[k], path);
        }
    } else {
        fd = open(path, flags, 0644);
    }
    if (fd < 0)
        return done(MC_OPEN, -4);
    files[k] = fd + 1;
    return done(MC_OPEN, k);
}

static int host_fd(int fd) { return fd >= 0 && fd < MAX_FILES && files[fd] ? files[fd] - 1 : -1; }

int sceMcClose(int fd)
{
    int h = host_fd(fd);
    if (h < 0)
        return done(MC_CLOSE, -4);
    close(h);
    files[fd] = 0;
    if (replaces[fd][0]) {
        char tmp[512 + sizeof TMP_SUFFIX];
        int n = 0, r;
        append(tmp, &n, sizeof tmp, replaces[fd]);
        append(tmp, &n, sizeof tmp, TMP_SUFFIX);
        r = rename(tmp, replaces[fd]);
        replaces[fd][0] = 0;
        if (r != 0)
            return done(MC_CLOSE, -5);   /* the old file stays as it was */
    }
    return done(MC_CLOSE, 0);
}

int sceMcRead(int fd, void *buf, int size)
{
    int h = host_fd(fd);
    long n = h < 0 ? -1 : read(h, buf, (dw2_size_t)size);
    return done(MC_READ, h < 0 ? -4 : n < 0 ? -5 : (int)n);
}

int sceMcWrite(int fd, const void *buf, int size)
{
    int h = host_fd(fd);
    long n = h < 0 ? -1 : write(h, buf, (dw2_size_t)size);
    return done(MC_WRITE, h < 0 ? -4 : n < 0 ? -5 : (int)n);
}

int sceMcSeek(int fd, int offset, int mode)
{
    int h = host_fd(fd);
    long r = h < 0 ? -1 : lseek(h, offset, mode);
    return done(MC_SEEK, h < 0 ? -4 : (int)r);
}

int sceMcMkdir(int port, int slot, const char *name)
{
    char path[512];
    (void)slot;
    if (host_path(port, name, path, sizeof path))
        return done(MC_MKDIR, -10);
    make_card();
    return done(MC_MKDIR, mkdir(path, 0755) == 0 ? 0 : -4);
}

int sceMcChdir(int port, int slot, const char *name, char *cur)
{
    char path[512], next[256];
    void *d;
    int k = 0;
    (void)slot;
    if (cur && port == 0) {
        int i;
        for (i = 0; cwd[0][i]; i++) cur[i] = cwd[0][i];
        cur[i] = 0;
    }
    if (!name)
        return done(MC_CHDIR, 0);
    if (host_path(port, name, path, sizeof path))
        return done(MC_CHDIR, -10);
    d = opendir(path);
    if (!d)
        return done(MC_CHDIR, -4);
    closedir(d);
    if (name[0] != '/') {
        append(next, &k, sizeof next, cwd[port]);
        if (k && next[k - 1] != '/')
            append(next, &k, sizeof next, "/");
    }
    append(next, &k, sizeof next, name);
    for (k = 0; next[k]; k++)
        cwd[port][k] = next[k];
    cwd[port][k] = 0;
    return done(MC_CHDIR, 0);
}

/* glibc's struct dirent (readdir) of the program's width: i386's (32-bit offsets, the name at 11) or x86-64's (the
   name at 19; read at 11, the 64-bit Linux program listed d_off's bytes as names and lost "." and "..").
   The Windows host's readdir (posix.c px_dirent) gives the same layout. */
struct dw2_dirent { __UINTPTR_TYPE__ ino; __INTPTR_TYPE__ off; unsigned short reclen; unsigned char type; char name[256]; };
_Static_assert(__builtin_offsetof(struct dw2_dirent, name) == (__SIZEOF_POINTER__ == 8 ? 19 : 11), "dirent name");

/* sceMcTblGetDir: created, modified (8 bytes each), size, attributes, two reserved words, the PDA application
   number, the name */
struct dw2_mc_entry {
    unsigned char created[8], modified[8];
    unsigned int size;
    unsigned short attr, reserve1;
    unsigned int reserve2, pda;
    char name[32];
};

static void entry(struct dw2_mc_entry *e, const char *name, int dir, unsigned int size)
{
    unsigned char *p = (unsigned char *)e;
    int i;
    for (i = 0; i < (int)sizeof *e; i++)
        p[i] = 0;
    /* a fixed date (2000-03-04 12:00), the release of the original game */
    e->created[3] = e->modified[3] = 12;
    e->created[4] = e->modified[4] = 4;
    e->created[5] = e->modified[5] = 3;
    e->created[6] = e->modified[6] = 2000 & 0xff;
    e->created[7] = e->modified[7] = 2000 >> 8;
    e->size = size;
    e->attr = dir ? 0x8427 : 0x8497;     /* exists, readable, writable, executable (+ subdirectory / file) */
    for (i = 0; i < 31 && name[i]; i++)
        e->name[i] = name[i];
}

static unsigned int file_size(const char *path)
{
    int fd = open(path, O_RDONLY);
    long n;
    if (fd < 0)
        return 0;
    n = lseek(fd, 0, 2);
    close(fd);
    return n > 0 ? (unsigned int)n : 0;
}

int sceMcGetDir(int port, int slot, const char *name, unsigned mode, int max, void *table)
{
    char path[512], file[512];
    struct dw2_mc_entry *t = (struct dw2_mc_entry *)table;
    int n = 0, len, k, i;
    void *d;
    (void)slot;
    (void)mode;
    if (host_path(port, name, path, sizeof path))
        return done(MC_GETDIR, -10);
    len = n_len(path);
    if (len >= 2 && path[len - 1] == '*' && path[len - 2] == '/') {
        /* every entry of a folder, with "." and ".." first as on a card */
        struct dw2_dirent *e;
        path[len - 2] = 0;
        d = opendir(path);
        if (!d)
            return done(MC_GETDIR, 0);
        if (n < max) entry(&t[n++], ".", 1, 0);
        if (n < max) entry(&t[n++], "..", 1, 0);
        while (n < max && (e = (struct dw2_dirent *)readdir(d)) != 0) {
            if (e->name[0] == '.' && (!e->name[1] || (e->name[1] == '.' && !e->name[2])))
                continue;
            {   /* a save being written (or one a crash left half written): not on the card */
                int nl = n_len(e->name), sl = (int)sizeof TMP_SUFFIX - 1, j;
                for (j = 0; nl >= sl && j < sl && e->name[nl - sl + j] == TMP_SUFFIX[j]; j++)
                    ;
                if (nl >= sl && j == sl)
                    continue;
            }
            k = 0;
            append(file, &k, sizeof file, path);
            append(file, &k, sizeof file, "/");
            append(file, &k, sizeof file, e->name);
            {
                void *sub = opendir(file);
                if (sub) {
                    closedir(sub);
                    entry(&t[n++], e->name, 1, 0);
                } else {
                    entry(&t[n++], e->name, 0, file_size(file));
                }
            }
        }
        closedir(d);
        return done(MC_GETDIR, n);
    }
    /* one entry: the named file or folder, if it exists */
    for (i = len; i > 0 && path[i - 1] != '/'; i--)
        ;
    d = opendir(path);
    if (d) {
        closedir(d);
        if (max > 0) entry(&t[n++], path + i, 1, 0);
    } else {
        int fd = open(path, O_RDONLY);
        if (fd >= 0) {
            close(fd);
            if (max > 0) entry(&t[n++], path + i, 0, file_size(path));
        }
    }
    return done(MC_GETDIR, n);
}

int sceMcFormat(int port, int slot)
{
    (void)slot;
    if (port != 0)
        return done(MC_FORMAT, -10);
    make_card();
    return done(MC_FORMAT, 0);
}
