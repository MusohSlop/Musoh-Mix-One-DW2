/* port/src/services.c: headless pad, memory card and sound services, libgcc and GCC 2.9 C++ runtime helpers
   (PC build only). These let the game run without a window, input or audio; each is replaced by the real port
   service later (SDL input, save files, the SPU2-style mixer). */
typedef unsigned int dw2_size_t;
void free(void *);
void abort(void);
void dw2_log(const char *a, const char *b);

/* ---------------------------------------------------------------- libpad: one DualShock 2, nothing pressed */

int scePadInit(int mode) { (void)mode; return 1; }
int scePadEnd(void) { return 1; }
int scePadPortOpen(int port, int slot, void *buf) { (void)port; (void)slot; (void)buf; return 1; }
int scePadPortClose(int port, int slot) { (void)port; (void)slot; return 1; }
int scePadGetState(int port, int slot) { (void)slot; return port == 0 ? 6 : 0; }   /* scePadStateStable / Disconn */
int scePadGetReqState(int port, int slot) { (void)port; (void)slot; return 0; }    /* scePadReqStateComplete */
int scePadInfoMode(int port, int slot, int term, int offs) { (void)port; (void)slot; (void)offs; return term == 1 ? 7 : 1; }
int scePadSetMainMode(int port, int slot, int offs, int lock) { (void)port; (void)slot; (void)offs; (void)lock; return 1; }
int scePadInfoAct(int port, int slot, int actno, int term) { (void)port; (void)slot; (void)actno; (void)term; return 0; }
int scePadSetActAlign(int port, int slot, const unsigned char *data) { (void)port; (void)slot; (void)data; return 1; }
int scePadSetActDirect(int port, int slot, const unsigned char *data) { (void)port; (void)slot; (void)data; return 1; }
int scePadRead(int port, int slot, unsigned char *data)
{
    int i;
    (void)slot;
    if (port != 0)
        return 0;
    for (i = 0; i < 32; i++)
        data[i] = 0;
    data[1] = 0x73;                      /* analog controller, 3 words of data */
    data[2] = 0xff;                      /* buttons: active low, none pressed */
    data[3] = 0xff;
    data[4] = data[5] = data[6] = data[7] = 0x80;   /* sticks centred */
    return 32;
}

/* ---------------------------------------------------------------- libmc: no memory card */

static int mc_last;
int sceMcInit(void) { return 0; }
int sceMcGetInfo(int port, int slot, int *type, int *free_, int *format)
{
    (void)port; (void)slot;
    if (type) *type = 0;
    if (free_) *free_ = 0;
    if (format) *format = 0;
    mc_last = -10;                       /* no card */
    return 0;
}
int sceMcSync(int mode, int *cmd, int *result)
{
    (void)mode;
    if (cmd) *cmd = 0;
    if (result) *result = mc_last;
    return 1;                            /* finished */
}
#define MC_NO_CARD { mc_last = -10; return 0; }
int sceMcOpen(int port, int slot, const char *name, int mode) { (void)port; (void)slot; (void)name; (void)mode; MC_NO_CARD }
int sceMcClose(int fd) { (void)fd; MC_NO_CARD }
int sceMcRead(int fd, void *buf, int size) { (void)fd; (void)buf; (void)size; MC_NO_CARD }
int sceMcWrite(int fd, const void *buf, int size) { (void)fd; (void)buf; (void)size; MC_NO_CARD }
int sceMcSeek(int fd, int offset, int mode) { (void)fd; (void)offset; (void)mode; MC_NO_CARD }
int sceMcMkdir(int port, int slot, const char *name) { (void)port; (void)slot; (void)name; MC_NO_CARD }
int sceMcChdir(int port, int slot, const char *path, char *cur) { (void)port; (void)slot; (void)path; (void)cur; MC_NO_CARD }
int sceMcGetDir(int port, int slot, const char *name, unsigned mode, int max, void *table) { (void)port; (void)slot; (void)name; (void)mode; (void)max; (void)table; MC_NO_CARD }
int sceMcFormat(int port, int slot) { (void)port; (void)slot; MC_NO_CARD }

/* ---------------------------------------------------------------- Koei sound libraries: silent */

int giKoeiAdsStatus;
#define SND0(name) int name() { return 0; }
SND0(kesSndInit) SND0(kesSndProcessBatch) SND0(kesSndSdProcBatch) SND0(kesSndGetRemoteStatus)
SND0(kesSndHSynAllSoundOff) SND0(kesSndHSynChNoteOff) SND0(kesSndHSynChNoteOn) SND0(kesSndHSynChProgram)
SND0(kesSndHSynChVolume) SND0(kesSndHSynGetChStat) SND0(kesSndHSynReserveVoice) SND0(kesSndHSynSetEffectAttr)
SND0(kesSndHSynSetOutputMode) SND0(kesSndHSynSetVolume)
SND0(koeiAdsInit) SND0(koeiAdsAlloc) SND0(koeiAdsFree) SND0(koeiAdsDefChannel) SND0(koeiAdsGetRemoteStatus)
SND0(koeiAdsGetStatus) SND0(koeiAdsLock) SND0(koeiAdsUnlock) SND0(koeiAdsPlay) SND0(koeiAdsSetLoop)
SND0(koeiAdsSetVolume) SND0(koeiAdsStop)
int koeiPlayMovie() { return 0; }

/* ---------------------------------------------------------------- libgcc soft-float helpers (fp-bit.c) */

int fptosi(float x)
{
    if (x != x) return 0;
    if (x >= 2147483648.0f) return 0x7fffffff;
    if (x <= -2147483648.0f) return (int)0x80000000u;
    return (int)x;
}
unsigned int fptoui(float x)
{
    if (x != x || x <= 0.0f) return 0;
    if (x >= 4294967296.0f) return 0xffffffffu;
    return (unsigned int)x;
}

/* ---------------------------------------------------------------- GCC 2.9 C++ runtime (libgcc / libstdc++ 2.9) */

void __builtin_delete(void *p) { free(p); }
void __builtin_vec_delete(void *p) { free(p); }
void *dw2_placement_new(unsigned int size, void *p) __asm__("__nw__FUiPv");
void *dw2_placement_new(unsigned int size, void *p) { (void)size; return p; }
void *dw2_placement_vec_new(unsigned int size, void *p) __asm__("__vn__FUiPv");
void *dw2_placement_vec_new(unsigned int size, void *p) { (void)size; return p; }
void __pure_virtual(void) { dw2_log("pure virtual function called", 0); abort(); }
/* Type-information initialisers called by the __tf<class> functions: the port does not use RTTI. */
void __rtti_si(void *ti, const char *name, void *base) { (void)ti; (void)name; (void)base; }
void __rtti_user(void *ti, const char *name) { (void)ti; (void)name; }
void _Unwind_Resume(void *e) { (void)e; dw2_log("C++ exception unwinding is not supported", 0); abort(); }
