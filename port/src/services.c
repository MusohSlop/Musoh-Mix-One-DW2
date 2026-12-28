/* port/src/services.c: headless pad, memory card and sound services, libgcc and GCC 2.9 C++ runtime helpers
   (PC build only). These let the game run without a window, input or audio; each is replaced by the real port
   service later (SDL input, save files, the SPU2-style mixer). */
typedef __SIZE_TYPE__ dw2_size_t;
void free(void *);
void abort(void);
void dw2_log(const char *a, const char *b);
char *getenv(const char *name);
#include "dw2_host.h"
extern dw2_host_api *dw2_host;

/* ---------------------------------------------------------------- libpad: one DualShock 2, nothing pressed */

int scePadInit(int mode) { (void)mode; return 1; }
int scePadEnd(void) { return 1; }
int scePadPortOpen(int port, int slot, void *buf) { (void)port; (void)slot; (void)buf; return 1; }
int scePadPortClose(int port, int slot) { (void)port; (void)slot; return 1; }
int scePadGetState(int port, int slot) { (void)slot; return port == 0 ? 6 : 0; }   /* scePadStateStable / Disconn */
int scePadGetReqState(int port, int slot) { (void)port; (void)slot; return 0; }    /* scePadReqStateComplete */
int scePadInfoMode(int port, int slot, int term, int offs) { (void)port; (void)slot; (void)offs; return term == 1 ? 7 : 1; }
int scePadSetMainMode(int port, int slot, int offs, int lock) { (void)port; (void)slot; (void)offs; (void)lock; return 1; }
/* Vibration. The pad is a DualShock 2: two actuators, number 0 the small motor (one bit: it runs or it does not),
   number 1 the large one (a byte: its speed). The game asks how many there are, says which byte of its six is
   whose (scePadSetActAlign) and then sends the six bytes whenever one changes (013_padfunc: StartActuator,
   DriveActuator, on hits taken and given). Until 2026-11-30 this answered "none", and nothing ever shook. */
static unsigned char pad_align[2][6] = { { 0, 1, 255, 255, 255, 255 }, { 0, 1, 255, 255, 255, 255 } };
int scePadInfoAct(int port, int slot, int actno, int term)
{
    (void)slot;
    if (port != 0)
        return 0;
    if (actno < 0)
        return 2;                       /* how many */
    if (actno > 1)
        return 0;
    switch (term) {
    case 1: return 1;                   /* function: a motor that turns */
    case 2: return actno ? 1 : 2;       /* the low-speed (heavy) one, the high-speed (light) one */
    case 3: return actno ? 1 : 0;       /* its data: a byte, a bit */
    case 4: return actno ? 20 : 10;     /* the current it draws, in 10 mA */
    default: return 0;
    }
}
int scePadSetActAlign(int port, int slot, const unsigned char *data)
{
    int i;
    (void)slot;
    if (port >= 0 && port < 2 && data)
        for (i = 0; i < 6; i++)
            pad_align[port][i] = data[i];
    return 1;
}
int scePadSetActDirect(int port, int slot, const unsigned char *data)
{
    int i, small = 0, large = 0;
    (void)slot;
    if (port < 0 || port > 1 || !data)
        return 1;
    for (i = 0; i < 6; i++) {
        if (pad_align[port][i] == 0) small = data[i] & 1;
        else if (pad_align[port][i] == 1) large = data[i];
    }
    if (dw2_host && dw2_host->version >= 10 && dw2_host->rumble && !getenv("DW2_PAD"))
        dw2_host->rumble(port, small, large);
    return 1;
}
/* Pad input. DW2_PAD scripts the buttons by vertical blank count for headless runs:
   DW2_PAD="300:start,310:-,600:cross" holds START from blank 300 to 309, nothing until 600, then CROSS. Names:
   select l3 r3 start up right down left l2 r2 l1 r1 triangle circle cross square, joined with '+'; and for the
   right stick held to one side: rsleft rsright rsup rsdown.
   DW2_STICKS scripts the sticks the same way, with values: "3300:255,128,128,128;3360:128,128,128,128" is right x,
   right y, left x, left y (0 left or up, 128 the centre, 255 right or down) from that blank on. */
unsigned int dw2_vblanks(void);
char *getenv(const char *name);
#include "dw2_host.h"

/* rand and srand as the PS2 C library has them (src/library/330_rand, newlib): the same sequence for the same seed,
   so AI decisions and effects follow the console (BUILD_PLAN 5.5). The host C library's rand differs. */
unsigned int dw2_rand_next = 1;            /* (platform.c reads it for DW2_DIGEST) */
void srand(unsigned int seed) { dw2_rand_next = seed; }
int rand(void) { return (int)((dw2_rand_next = dw2_rand_next * 1103515245u + 12345u) & 0x7fffffffu); }

/* the host's services (dw2_host.h): set by a host program before the image starts, null in the Linux build */
dw2_host_api *dw2_host;
#ifndef DW2_HOST_WINDOWS
__thread unsigned char dw2_thread_block_storage[DW2_HOST_TLS_BYTES] __attribute__((aligned(16)));
#else   /* the Windows program: in the executable's static thread-local data (dw2_host.h) */
unsigned char dw2_thread_block_storage[DW2_HOST_TLS_BYTES] __attribute__((section(".tls$dw2"), aligned(16)));
#endif

/* The columns a wide picture has on each side of the game's 640 (the GPU renderer at 16:9 or 21:9; 0 otherwise).
   The game's view is made as wide (004_view/SetView.c). */
int dw2_pc_wide(void)
{
    return dw2_host && dw2_host->version >= 5 && dw2_host->gpu ? dw2_host->gpu->option(DW2_OPT_WIDE) : 0;
}

/* sceVu0ClipAll with the wide picture's columns beside the game's 640 (dw2_wide_clip.h). 4:3: the game's own test. */
int dw2m_ClipAll(float *lo, float *hi, float (*m)[4], float (*v)[4], int n);     /* vu0lib.c */
int dw2_clip_all_wide(const float *lo, const float *hi, const float *m, const float *v, int n)
{
    float a[4] __attribute__((aligned(16))), b[4] __attribute__((aligned(16))), pad = (float)dw2_pc_wide();
    __builtin_memcpy(a, lo, 16);
    __builtin_memcpy(b, hi, 16);
    a[0] -= pad;
    b[0] += pad;
    return dw2m_ClipAll(a, b, (float (*)[4])m, (float (*)[4])v, n);
}

/* This run was started by the run before to carry on in the option screen (another text language was chosen
   there: port/include/pc_option_rows.h), and what that run handed over (dw2_host.h carry). */
int dw2_pc_resume(void)
{
    return dw2_host && dw2_host->version >= 9 && dw2_host->setting ? dw2_host->setting(DW2_OPT_RESUME) : 0;
}

int dw2_pc_carry(int op, int slot, void *data, int size)
{
    return dw2_host && dw2_host->version >= 9 && dw2_host->carry ? dw2_host->carry(op, slot, data, size) : 0;
}

static unsigned int pad_bit(const char *s, int n)
{
    static const char *names[16] = { "select", "l3", "r3", "start", "up", "right", "down", "left",
                                     "l2", "r2", "l1", "r1", "triangle", "circle", "cross", "square" };
    int i, k;
    static const char *sticks[4] = { "rsleft", "rsright", "rsup", "rsdown" };
    for (i = 0; i < 16; i++) {
        for (k = 0; k < n && names[i][k] == s[k]; k++)
            ;
        if (k == n && !names[i][k])
            return 1u << i;
    }
    for (i = 0; i < 4; i++) {
        for (k = 0; k < n && sticks[i][k] == s[k]; k++)
            ;
        if (k == n && !sticks[i][k])
            return 0x10000u << i;
    }
    return 0;
}

static unsigned int dw2_pad_buttons(void)
{
    const char *p = getenv("DW2_PAD");
    unsigned int dw2_script_clock(void);
    unsigned int now = dw2_script_clock(), state = 0;
    while (p && *p) {
        unsigned int at = 0, b = 0;
        while (*p >= '0' && *p <= '9')
            at = at * 10 + (unsigned int)(*p++ - '0');
        if (*p == ':')
            p++;
        while (*p && *p != ',') {
            const char *w = p;
            while (*p && *p != ',' && *p != '+')
                p++;
            b |= pad_bit(w, (int)(p - w));
            if (*p == '+')
                p++;
        }
        if (*p == ',')
            p++;
        if (at > now)
            break;
        state = b;
    }
    return state;
}

int scePadRead(int port, int slot, unsigned char *data)
{
    int i;
    (void)slot;
    if (port != 0)
        return 0;
    for (i = 0; i < 32; i++)
        data[i] = 0;
    {
        void dw2_voice_poll(void);       /* cdvd.c: the voice setting, once a frame on the game thread */
        dw2_voice_poll();
    }
    data[1] = 0x73;                      /* analog controller, 3 words of data */
    data[4] = data[5] = data[6] = data[7] = 0x80;   /* sticks centred */
    {
        unsigned int b = dw2_pad_buttons();   /* bit set = pressed */
        unsigned char sticks[4];
        if (!getenv("DW2_PAD") && dw2_host && dw2_host->pad && dw2_host->pad(port, &b, sticks)) {
            data[4] = sticks[0]; data[5] = sticks[1]; data[6] = sticks[2]; data[7] = sticks[3];
        }
        {   /* the script's sticks */
            const char *p = getenv("DW2_STICKS");
            unsigned int now = dw2_vblanks();
            while (p && *p) {
                unsigned int at = 0, v[4], k;
                while (*p >= '0' && *p <= '9')
                    at = at * 10 + (unsigned int)(*p++ - '0');
                if (*p == ':')
                    p++;
                for (k = 0; k < 4; k++) {
                    v[k] = 0;
                    while (*p >= '0' && *p <= '9')
                        v[k] = v[k] * 10 + (unsigned int)(*p++ - '0');
                    if (*p == ',')
                        p++;
                }
                if (*p == ';')
                    p++;
                if (at > now)
                    break;
                for (k = 0; k < 4; k++)
                    data[4 + k] = (unsigned char)(v[k] > 255 ? 255 : v[k]);
            }
        }
        if (b & 0x10000u) data[4] = 0x00;       /* the script's right stick */
        if (b & 0x20000u) data[4] = 0xff;
        if (b & 0x40000u) data[5] = 0x00;
        if (b & 0x80000u) data[5] = 0xff;
        {
            extern unsigned char dw2_pad_sticks[4];
            dw2_pad_sticks[0] = data[4]; dw2_pad_sticks[1] = data[5]; dw2_pad_sticks[2] = data[6]; dw2_pad_sticks[3] = data[7];
        }
        data[2] = (unsigned char)~b;     /* buttons: active low */
        data[3] = (unsigned char)~(b >> 8);
    }
    return 32;
}

/* libmc: port/src/memcard.c */

/* ---------------------------------------------------------------- Koei sound libraries: silent */


/* kesSnd* (sound effects and voices): audio.c */
/* koeiAds* (the music stream): audio.c */
/* koeiPlayMovie (the movie player): movie.c */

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
/* operator new and new[]: from the game's heap, as the PS2's (libgcc's loop over the new-handler is left out: the
   game sets none, and its callers test the result for 0) */
void *malloc(unsigned int size);
void *__builtin_new(unsigned int size) { return malloc(size ? size : 1); }
void *__builtin_vec_new(unsigned int size) { return malloc(size ? size : 1); }
void *dw2_placement_new(unsigned int size, void *p) __asm__("__nw__FUiPv");
void *dw2_placement_new(unsigned int size, void *p) { (void)size; return p; }
void *dw2_placement_vec_new(unsigned int size, void *p) __asm__("__vn__FUiPv");
void *dw2_placement_vec_new(unsigned int size, void *p) { (void)size; return p; }
void __pure_virtual(void) { dw2_log("pure virtual function called", 0); abort(); }
/* Type-information initialisers called by the __tf<class> functions: the port does not use RTTI. */
void __rtti_si(void *ti, const char *name, void *base) { (void)ti; (void)name; (void)base; }
void __rtti_user(void *ti, const char *name) { (void)ti; (void)name; }
void _Unwind_Resume(void *e) { (void)e; dw2_log("C++ exception unwinding is not supported", 0); abort(); }
