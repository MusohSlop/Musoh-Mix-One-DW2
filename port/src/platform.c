/* port/src/platform.c: the EE kernel, SIF/IOP, GS timing and device services the game calls (PC build only).

   Interrupts: AddIntcHandler / EnableIntc keep the game's handlers; the vertical blank (60 Hz, 50 with PAL timing)
   is run by the game's own thread where it waits (dw2_vblank_poll, Step 10.2): each tick flips the display's field
   (r_display_field) and calls the enabled handlers for INTC_VBLANK_S (2) and INTC_VBLANK_E (3). r_vsync (the
   game's sceGsSyncV on the PS2) waits for the next tick. With DW2_WATCHDOG=N in the environment, a CPU-time signal prints a backtrace after N
   seconds and exits (the build guest has no debugger).
   SIF/IOP: the IOP is not emulated; module loads, reboots and syncs succeed at once.
   (No GS, DMA, VIF or VU: the game's frames are the renderer's command lists, port/src/render.c.) */

typedef __SIZE_TYPE__ dw2_size_t;
typedef void (*dw2_sighandler)(int);
dw2_sighandler signal(int sig, dw2_sighandler handler);
struct dw2_timeval { long tv_sec, tv_usec; };
struct dw2_itimerval { struct dw2_timeval interval, value; };
int setitimer(int which, const struct dw2_itimerval *nv, struct dw2_itimerval *old);
int pause(void);
int backtrace(void **buffer, int size);
void backtrace_symbols_fd(void *const *buffer, int size, int fd);
char *getenv(const char *name);
int atoi(const char *s);
void _exit(int status);
void dw2_log(const char *a, const char *b);
int sched_yield(void);
void dw2_fpu_mode(void);
void dw2_fpe_arm(void);
void dw2_draw_vsync(void);
void dw2_audio_tick(void);

/* ---------------------------------------------------------------- interrupts and the vertical blank */

#define DW2_MAX_HANDLERS 16
/* A cause's handlers form a chain, as in the PS2 kernel: AddIntcHandler(cause, fn, next) puts the new one at the
   head when next is 0 (what the game always passes), at the tail when it is -1, and a handler that returns -1 ends
   the chain for that interrupt. The attract opening depends on both: its vertical-blank handler goes in front of
   the main game's and returns -1, so the main game's per-frame drawing (main_callback, which returns 0) rests
   while the opening runs. (Until 2026-11-29 every handler was called, in the order of the table: the title
   screen's frame went on being drawn over the opening's.) */
static struct { int cause; int (*fn)(int); int used; int order; } handlers[DW2_MAX_HANDLERS];
static int handler_head, handler_tail;
static volatile unsigned int intc_mask;
static volatile unsigned int vblank_count;
static volatile int in_tick;

static void run_handlers(int cause)
{
    int i;
    if (!(intc_mask & (1u << cause)))
        return;
    {
        int last = -0x7fffffff - 1, first = 1;
        for (;;) {                          /* the chain in order: the smallest order above the last one called */
            int best = -1;
            for (i = 0; i < DW2_MAX_HANDLERS; i++)
                if (handlers[i].used && handlers[i].cause == cause && (first || handlers[i].order > last) &&
                    (best < 0 || handlers[i].order < handlers[best].order))
                    best = i;
            if (best < 0)
                break;
            first = 0;
            last = handlers[best].order;
            if (handlers[best].fn(cause) == -1)
                break;
        }
    }
}

/* DW2_UNITLOG=N: every N vertical blanks, the display slots (008_mdlview's gDData): the game mode, which of the
   first 28 unit slots and of the first 28 horse slots are shown, how many of all the battle's are (EVERY UNIT DRAWN
   gives it more than 28 of each: disp_slots.c), and the first unit's two weapon models (pointer, packet count) */
extern int dw2_disp_more, dw2_disp_ready;   /* disp_slots.c: only probe a live display buffer */
void dw2_disp_report(void);
int snprintf(char *s, __SIZE_TYPE__ n, const char *f, ...);
int open(const char *path, int flags, ...);
int write(int fd, const void *buf, __SIZE_TYPE__ n);
int close(int fd);
extern unsigned char *gDData __attribute__((weak));
extern int gGameMode __attribute__((weak));
extern unsigned char group_info[] __attribute__((weak));
/* the display model's fields the probe reads (008_mdlview.h MdlUnit and MdlSide, 024_ddinit.h Model and Block):
   the PS2's offsets, and on x86-64 the canonical layout's (the model's six pointers at 0x08-0x30, the sides
   16-aligned at 0x3d0, 0xed0 bytes each, a Model's count after its texture and data pointer). A model's packet
   word (its Block's word 2) is a PS2 address only in the 32-bit window build; on x86-64 the packets are not
   dumped. */
#if __SIZEOF_POINTER__ == 8
int dw2_in_heap(__UINTPTR_TYPE__ a);                 /* heap.c */
#define UL_UNIT 0x2250
#define UL_ACTIVE 0x3e
#define UL_COORDS 0x38
#define UL_BONES 0x3a
#define UL_MODEL(i) (0x3d0 + (i) * 0xed0 + 0xeb8)
#define UL_COUNT 16
#define UL_PARTS 24
#define UL_IN_RAM(a) dw2_in_heap(a)
#define UL_PACKETS(a) 0
#define UL_PX "%lx"
#define UL_PV unsigned long
#else
#define UL_UNIT 0x21e0
#define UL_ACTIVE 0x26
#define UL_COORDS 0x20
#define UL_BONES 0x22
#define UL_MODEL(i) (0x3b0 + (i) * 0xec0 + 0xeb4)
#define UL_COUNT 12
#define UL_PARTS 16
#define UL_IN_RAM(a) ((a) >= 0x100000 && (a) < 0x2000000)  /* (a PS2 RAM address: the 32-bit window build's) */
#define UL_PACKETS(a) UL_IN_RAM(a)
#define UL_PX "%x"
#define UL_PV unsigned int
#endif
/* Every 600 vertical blanks (60 when profiling), a line on where a picture's time goes:
   the pictures the game finished, and for one of them on average the game's own work (its thread's time but for
   the vertical-blank handlers and its sleeps), its wait for the last picture's drawing to be played (r_send_settle),
   the time the render thread took to play it (the models and the stage computed in C, VIF1's share of dw2_times)
   with its waits for room in the drawing thread's queue, and the drawing thread's time recording and sending the
   draws to the GPU. A line is written only while pictures are being made. */
static unsigned int nap_us;             /* the time the game's thread slept for a vertical blank (vblank_nap) */
extern int dw2_frame_parity;
extern unsigned int dw2_settle_us;
static long long now_us(void);
extern unsigned int dw2_times[8];
void dw2_gpu_timing(unsigned int out[8]);      /* render_gpu.c */
static void timing_line(void)
{
    static long long last;
    static unsigned int interval;
    static unsigned int pictures, parity = 2, t0[8], settle0, nap0, g0[8], m0[2];
    long long now;
    unsigned int p = (unsigned int)*(volatile int *)&dw2_frame_parity & 1;
    if (p != parity) {
        parity = p;
        pictures++;
    }
    if (!interval)
        interval = getenv("DW2_GPUSTATS") ? 60 : 600;
    if (vblank_count % interval)
        return;
    now = now_us();
    if (last && pictures) {
        char line[320];
        unsigned int wall = (unsigned int)(now - last), tick = dw2_times[6] - t0[6], nap = nap_us - nap0;
        unsigned int game = wall > tick + nap ? wall - tick - nap : 0, n = pictures;
        snprintf(line, sizeof line, "%u.%u s, %u pictures (%u a second); a picture: the game %u.%u ms, waiting for its drawing %u.%u ms; "
                 "models and stage %u.%u ms (waiting for room %u.%u); recording the draws %u.%u ms",
                 wall / 1000000, wall / 100000 % 10, n, (unsigned int)((unsigned long long)n * 1000000 / (wall ? wall : 1)),
                 game / n / 1000, game / n / 100 % 10, (dw2_settle_us - settle0) / n / 1000, (dw2_settle_us - settle0) / n / 100 % 10,
                 (dw2_times[0] - t0[0]) / n / 1000, (dw2_times[0] - t0[0]) / n / 100 % 10,
                 (dw2_times[5] - t0[5]) / n / 1000, (dw2_times[5] - t0[5]) / n / 100 % 10,
                 (dw2_times[2] - t0[2]) / n / 1000, (dw2_times[2] - t0[2]) / n / 100 % 10);
        dw2_log("timing: ", line);
        {   /* the drawing thread's share (render_gpu.c dw2_gpu_timing) */
            unsigned int g[8], d[8], k;
            dw2_gpu_timing(g);
            for (k = 0; k < 8; k++)
                d[k] = g[k] - g0[k];
            extern unsigned int dw2_model_time[2];          /* native_model.c */
            unsigned int mn = dw2_model_time[0] - m0[0], mu = dw2_model_time[1] - m0[1];
            snprintf(line, sizeof line, "a picture: %u models, %u.%u ms computing them; %u draws of %u primitives, %u.%u ms "
                     "handing them to the GPU's driver, %u.%u ms showing (%u shows); %u textures decoded, %u uploads, %u reads",
                     mn / n, mu / n / 1000, mu / n / 100 % 10,
                     d[0] / n, d[4] / n, d[1] / n / 1000, d[1] / n / 100 % 10, d[2] / n / 1000, d[2] / n / 100 % 10,
                     d[3], d[5] / n, d[6] / n, d[7]);
            dw2_log("timing: ", line);
        }
    }
    last = now;
    pictures = 0;
    __builtin_memcpy(t0, dw2_times, sizeof t0);
    settle0 = dw2_settle_us;
    nap0 = nap_us;
    dw2_gpu_timing(g0);
    {
        extern unsigned int dw2_model_time[2];
        m0[0] = dw2_model_time[0];
        m0[1] = dw2_model_time[1];
    }
}

static void unit_probe(void)
{
    static int every = -2;
    char line[224];
    unsigned int units = 0, horses = 0, shown = 0, rode = 0, i, n[2] = { 0, 0 };
    unsigned int slots = 28u + (unsigned int)dw2_disp_more;
    __UINTPTR_TYPE__ w[2] = { 0, 0 };
    if (every == -2) {
        const char *e = getenv("DW2_UNITLOG");
        every = e ? atoi(e) : 0;
    }
    if (every <= 0 || vblank_count % (unsigned int)every || !dw2_disp_ready || !&gDData || !gDData)
        return;
    for (i = 0; i < slots; i++) {
        if (gDData[i * UL_UNIT + UL_ACTIVE]) {
            shown++;
            if (i < 28) units |= 1u << i;
        }
        if (gDData[(i + slots) * UL_UNIT + UL_ACTIVE]) {
            rode++;
            if (i < 28) horses |= 1u << i;
        }
    }
    for (i = 0; i < 2; i++) {
        w[i] = *(__UINTPTR_TYPE__ *)(gDData + UL_MODEL(i));
        if (UL_IN_RAM(w[i]))
            n[i] = *(unsigned int *)(w[i] + UL_COUNT);
    }
    snprintf(line, sizeof line, "mode %x units %07x horses %07x (%u and %u of %u) coords %d bones %d weapon " UL_PX " (%u) " UL_PX " (%u)",
             (unsigned int)gGameMode, units, horses, shown, rode, slots, *(short *)(gDData + UL_COORDS),
             *(short *)(gDData + UL_BONES), (UL_PV)w[0], n[0], (UL_PV)w[1], n[1]);
    dw2_log("units: ", line);
    dw2_disp_report();
    if (&group_info) {   /* the battle's groups (016_comalgo's Info, 0x50 bytes): alive, on the field, could be */
        unsigned int s, j, alive[2] = { 0, 0 }, field[2] = { 0, 0 }, could[2] = { 0, 0 };
        static unsigned int most;
        for (s = 0; s < 2; s++)
            for (j = 0; j < 255; j++) {
                const unsigned char *g = group_info + (s * 255 + j) * 0x50;
                const unsigned char *d;
#if __SIZEOF_POINTER__ == 8
                int off = *(const int *)(g + 0x4c);
                d = off ? (const unsigned char *)group_info + off : 0;
#else
                d = (const unsigned char *)(__UINTPTR_TYPE__)*(const unsigned int *)(g + 0x4c);
#endif
                if (!d || g[0x39])
                    continue;
                alive[s]++;
                if (g[0x35] != 145)
                    field[s]++;
                if (d[0x12])
                    could[s]++;
            }
        if (could[0] + could[1] > most)
            most = could[0] + could[1];
        snprintf(line, sizeof line, "alive %u+%u on the field %u+%u could be %u+%u (most %u)", alive[0], alive[1],
                 field[0], field[1], could[0], could[1], most);
        dw2_log("groups: ", line);
    }
    {   /* once: the start of the first weapon's first packet (the VIF codes of a rigid model) */
        static int dumped;
        if (!dumped && n[0] && n[0] < 64) {
            __UINTPTR_TYPE__ refs = *(__UINTPTR_TYPE__ *)(w[0] + UL_PARTS);
            unsigned int q;
            if (UL_IN_RAM(refs)) {
                unsigned int qwc = *(unsigned int *)(refs + 4), pk = *(unsigned int *)(refs + 8);
                dumped = 1;
                snprintf(line, sizeof line, "tex0 %08x%08x refs " UL_PX " qwc %u packet %x", *(unsigned int *)(w[0] + 4),
                         *(unsigned int *)w[0], (UL_PV)refs, qwc, pk);
                dw2_log("weapon: ", line);
                for (q = 0; q < 24 && q < qwc && UL_PACKETS(pk); q++) {
                    const unsigned int *d = (const unsigned int *)(__UINTPTR_TYPE__)(pk + q * 16);
                    snprintf(line, sizeof line, "%02u: %08x %08x %08x %08x", q, d[0], d[1], d[2], d[3]);
                    dw2_log("weapon: ", line);
                }
            }
        }
    }
}

/* DW2_POKE=name+HEX=HEX[,name+HEX=HEX...]: for tests, a word written into a named global at that offset, at every
   vertical blank (what a save would hold: DW2_POKE=gstatus+1e20=1 is OPENING EDIT unlocked, gstatus+1e1c=1 the
   BGM test). Up to eight. */
void *dlsym(void *handle, const char *name);
static void poke(void)
{
    static int n = -1;
    static unsigned int *at[8], val[8];
    int i;
    if (n < 0) {
        const char *p = getenv("DW2_POKE");
        n = 0;
        while (p && *p && n < 8) {
            char name[96];
            unsigned int off = 0, v = 0;
            int k = 0;
            void *a;
            while (*p && *p != '+' && *p != '=' && *p != ',' && k < 95)
                name[k++] = *p++;
            name[k] = 0;
            if (*p == '+')
                for (p++; *p && *p != '=' && *p != ','; p++)
                    off = off * 16 + (unsigned int)(*p <= '9' ? *p - '0' : (*p | 32) - 'a' + 10);
            if (*p == '=')
                for (p++; *p && *p != ','; p++)
                    v = v * 16 + (unsigned int)(*p <= '9' ? *p - '0' : (*p | 32) - 'a' + 10);
            if (*p == ',')
                p++;
            a = dlsym(0, name);
            if (a) {
                at[n] = (unsigned int *)((char *)a + off);
                val[n++] = v;
            } else
                dw2_log("poke: no such global: ", name);
        }
    }
    for (i = 0; i < n; i++)
        *at[i] = val[i];
}

/* DW2_PEEK=name[,name...]: the first word of each named global (the program is linked -rdynamic) */
static void peek(void)
{
    const char *p = getenv("DW2_PEEK");
    static const char hx[] = "0123456789abcdef";
    while (p && *p) {
        char name[96], line[128];
        int k = 0, n = 0, d;
        unsigned int *a;
        while (*p && *p != ',' && k < 95)
            name[k++] = *p++;
        name[k] = 0;
        if (*p == ',')
            p++;
        {   /* name+HEX: a word at that offset */
            int j, off = 0;
            for (j = 0; name[j] && name[j] != '+'; j++)
                ;
            if (name[j] == '+') {
                const char *h = name + j + 1;
                name[j] = 0;
                while (*h) { int c = *h++; off = off * 16 + (c <= '9' ? c - '0' : (c | 32) - 'a' + 10); }
            }
            /* *name: the object the pointer `name` points at, 16 words of it; &name: 16 words of `name` itself */
            a = (unsigned int *)dlsym(0, name[0] == '*' || name[0] == '&' ? name + 1 : name);
            if (a && name[0] == '*')
                a = *(unsigned int **)a;
            if (a)
                a = (unsigned int *)((char *)a + off);
        }
        while (name[n]) { line[n] = name[n]; n++; }
        line[n++] = ' ';
        line[n++] = '=';
        line[n++] = ' ';
        if (a && (name[0] == '*' || name[0] == '&') && n < 96) {
            char many[320];
            int w, m = 0;
            for (w = 0; w < 16; w++) {
                for (d = 28; d >= 0; d -= 4) many[m++] = hx[(a[w] >> d) & 15];
                many[m++] = ' ';
            }
            many[m] = 0;
            line[n] = 0;
            dw2_log("peek: ", line);
            dw2_log("peek:   ", many);
            continue;
        }
        if (a)
            for (d = 28; d >= 0; d -= 4) line[n++] = hx[(*a >> d) & 15];
        else
            line[n++] = '?';
        line[n] = 0;
        dw2_log("peek: ", line);
    }
}

/* The display's field follows real time, as on the hardware: it changes once per field (16.683 ms), at the end of
   vertical blank, about 1.4 ms after the vertical-blank-start interrupt. During that interrupt FIELD still shows
   the field that just ended; set_main_callback starts its counter at FIELD, and main_callback spins until FIELD
   differs from the counter's parity. A delayed tick can miss the change entirely and wait for the next one.
   A clock thread keeps FIELD current during such waits. Native Windows battles select the preceding field
   directly in r_callback_field. */
struct dw2_timespec { long tv_sec, tv_nsec; };
int clock_gettime(int clock, struct dw2_timespec *ts);
#include "region.h"
#include "dw2_regions.h"
#include "dw2_scene.h"
#define FIELD_US ((long long)DW2_FIELD_US_OF(DW2_PAL))        /* 16.683 ms, or 20 ms with PAL timing */
static volatile long long field_epoch;

static long long now_us(void)
{
    struct dw2_timespec ts;
    clock_gettime(1, &ts);                    /* CLOCK_MONOTONIC */
    return (long long)ts.tv_sec * 1000000LL + ts.tv_nsec / 1000;
}

long long dw2_now_us(void) { return now_us(); }

/* Where the frame time goes, in microseconds since the start (the frame log prints the differences):
   0 VIF1 transfers (VU1), 1 GIF transfers, 2 the GS thread parsing and drawing, 3 gs_sync waits, 4 waits for room
   in the raster ring, 5 waits for room in the GIF queue, 6 the vertical-blank handlers, 7 handlers run. */
unsigned int dw2_times[8];

static int lockstep;
/* the field the screen shows now (0 or 1): what the game reads to know which picture is on show and where the next
   one is to be drawn (r_display_field) */
static volatile int display_field;
int r_display_field(void) { return display_field; }
int r_callback_field(unsigned int counter)
{
#if __SIZEOF_POINTER__ == 8 && defined(DW2_HOST_WINDOWS)
    if (!lockstep)
        return dw2_scene_prior_field(vblank_count, counter, display_field);
#else
    (void)counter;
#endif
    return display_field;
}
static void field_set(int odd)
{
    display_field = odd != 0;
}
/* (lockstep: FIELD follows the blanks, not the clock; set by vblank_tick around the handlers. set_main_callback
   copies FIELD into giVSyncCnt and the frame's parity once, and read at any moment of real time that made the
   rest of a run depend on the clock, 2026-12-01) */
void dw2_field_update(void)
{
    long long e = field_epoch;
    if (!e || lockstep > 0)
        return;
    field_set((int)(((now_us() - e + 1000 * FIELD_US) / FIELD_US) & 1));
}

/* the GS clock: a thread that keeps FIELD current, so it also changes while an interrupt handler on the game's
   thread waits for it */
typedef unsigned long dw2_pthread_t;
int pthread_create(dw2_pthread_t *t, const void *attr, void *(*fn)(void *), void *arg);
int pthread_sigmask(int how, const void *set, void *old);
int nanosleep(const struct dw2_timespec *req, struct dw2_timespec *rem);

/* EE timer 1, as the game uses it (native plan, Step 9.1). set_main_callback (003_system) starts it, mode 0x83:
   the bus clock / 256 = 576 kHz, from 0; the game seeds rand() from its 16-bit count where it wants chance: which
   stage and officer the attract demo shows (get_can_use_demo) and each battle's officers' behaviour (init_comalgo,
   load_comalgo). Under the PC switch those call these instead of the timer's registers (timer 0, which the game
   starts too, is never read). Before 2026-11-30 the count stayed 0, so every run showed the same demo playing the
   same way. DW2_FIXED_SEED=1 keeps it at 0, for runs that are to repeat exactly. */
static int timers_fixed = -1;
static long long timer_from = -1;
void dw2_timer_start(void)
{
    timer_from = now_us();
}
unsigned int dw2_timer_count(void)
{
    if (timers_fixed < 0)
        timers_fixed = getenv("DW2_FIXED_SEED") != 0;
    if (timers_fixed || timer_from < 0)
        return 0;
    return (unsigned int)((now_us() - timer_from) * 576 / 1000) & 0xffffu;
}

static void *gs_clock(void *arg)
{
    unsigned int all[32];
    int i;
    (void)arg;
    for (i = 0; i < 32; i++)
        all[i] = 0xffffffffu;
    pthread_sigmask(0, all, 0);               /* SIG_BLOCK: interrupts belong to the game's thread */
    for (;;) {
        /* FIELD changes once a field and at a known moment, so the thread sleeps until then (it woke ten
           thousand times a second to look, and on Windows never slept at all). */
        struct dw2_timespec nap = { 0, 1000000 };
        long long e = field_epoch;
        dw2_field_update();
        if (e) {
            long long left = FIELD_US - (now_us() - e + 1000 * FIELD_US) % FIELD_US + 30;
            nap.tv_nsec = (long)(left * 1000);
        }
        nanosleep(&nap, 0);
    }
    return 0;
}

/* The game waits for its vertical-blank handler in loops that do nothing (`while (!gbMainRun) {}` in wait_vsync,
   the same on a counter in RunOpening): the PS2 has one processor and nothing else to give it to. On the PC such a
   loop is a core at 100 % for as long as the game runs. Under a PC guard the loops call this: the thread sleeps
   until the vertical blank is due, runs its handlers (dw2_vblank_poll), and the loop looks again. */
static volatile int game_waits;         /* the game's thread waits for a vertical blank (DW2_LOCKSTEP) */
static volatile int load_waits;         /* a disc read waits for one (dw2_lockstep_read) */
void dw2_vblank_poll(void);
static void vblank_nap(void);
void dw2_pc_idle(void)
{
    game_waits = 1;
    dw2_vblank_poll();
    if (game_waits)
        vblank_nap();
}

/* ---------------------------------------------------------------- tests: lockstep and the tick digest

   DW2_LOCKSTEP=1: a vertical blank reaches the game only while its thread waits for one (dw2_pc_idle), so every
   tick of the game sees exactly one, however long the tick took, and a run with the same scripted pad
   (DW2_PAD, counted in vertical blanks) and DW2_FIXED_SEED=1 repeats tick for tick. (Since Step 10.2 every
   blank is given at a wait, lockstep or not: a loop that waits without dw2_pc_idle would wait for ever. The
   lockstep runs of Free Mode, the soak and the opening never needed the 10 s fallback of the signal model, whose
   log line said when a blank was given without a wait.)

   DW2_DIGEST=file: at every vertical blank the game waited for, one line "blank hash": a hash of what the game
   simulates (maindata, the groups and units, the player, the random seed). The native-renderer work proves with
   it that a change of drawing moved nothing of the game (docs/pc_port/NATIVE_PLAN.md, Step 0). */
static int lockstep = -1;
static unsigned int waited_ticks;       /* vertical blanks the game waited for */
/* the clock of a scripted pad (services.c): vertical blanks, or in lockstep the blanks the game waited for, so
   time spent loading from the disc (real time) does not move the script against the game */
unsigned int dw2_script_clock(void)
{
    return lockstep > 0 ? waited_ticks : vblank_count;
}
volatile int dw2_render_waiting;         /* render.c, render_gpu.c: the game's thread waits for its sends to be played or drawn */
static int lockstep_hold(void)
{
    static long long last;
    long long t = now_us();
    if (lockstep < 0)
        lockstep = getenv("DW2_LOCKSTEP") != 0;
    if (!lockstep)
        return 0;
    if (dw2_render_waiting && last && t - last < 30000000)
        return 1;                       /* a transfer the game waits for: its length is the machine's, not a tick */
    if (!game_waits && !load_waits)
        return 1;                       /* (a poll outside a wait: lockstep gives blanks only to waits) */
    last = t;
    return 0;
}

/* (2026-12-01: hashing heap pointers by their offset made equal values differ between builds, a number in the
   heap's low range in the window not being a pointer; the heap's start was rounded to 64 KB instead. Since Step 9.5
   the arena lies high, where no game number falls, and fnv_canon hashes its pointers as the window's addresses.) */
static unsigned int fnv(unsigned int h, const void *p, unsigned int n)
{
    const unsigned char *b = (const unsigned char *)p;
    unsigned int i;
    for (i = 0; i < n; i++)
        h = (h ^ b[i]) * 16777619u;
    return h;
}

/* the game's state word by word, each as dw2_canon_word gives it (heap.c: a pointer into the heap's arena as the
   address it had when the heap lay in the PS2 RAM window, Step 9.5), so builds whose memory lies elsewhere hash
   the same; everything else as it is */
unsigned int dw2_canon_word(unsigned int w);
static unsigned int fnv_canon(unsigned int h, const void *p, unsigned int n)
{
    const unsigned int *w = (const unsigned int *)p;
    unsigned int i, c;
    for (i = 0; i < n / 4; i++) {
        c = dw2_canon_word(w[i]);
        h = fnv(h, &c, 4);
    }
    return h;
}

/* the canonical words of an object, to a file (DW2_DIGESTDUMP) */
static void canon_dump(int d, const void *p, unsigned int n)
{
    const unsigned int *w = (const unsigned int *)p;
    unsigned int c[256], i, k;
    for (i = 0; i < n / 4; i += k) {
        for (k = 0; k < 256 && i + k < n / 4; k++)
            c[k] = dw2_canon_word(w[i + k]);
        write(d, c, k * 4);
    }
}

extern unsigned char maindata[], group_info[], gPlayerData[];
extern unsigned char *unit_group;
extern unsigned int dw2_rand_next;            /* services.c: the game's rand() */
void dw2_alloc_log_flush(void);               /* heap.c */
const unsigned char *dw2_wide_object(int k, unsigned int *size);     /* digest64.c (the 64-bit program) */
static void digest(int waited)
{
    static int fd = -2;
    char line[48];
    unsigned int h = 2166136261u;
    if (fd == -2) {
        const char *p = getenv("DW2_DIGEST");
        fd = p ? open(p, 0x241, 0644) : -1;              /* O_WRONLY | O_CREAT | O_TRUNC */
    }
    if (fd < 0 || !waited)
        return;
    dw2_alloc_log_flush();                  /* (heap.c: DW2_ALLOCLOG, written up to this tick) */
#if __SIZEOF_POINTER__ == 8
    {   /* the 64-bit program: its objects in the 32-bit program's layout, its pointers as that program's words
           (digest64.c, DW2_WIDEMAP) */
        int k;
        for (k = 0; k < 4; k++) {
            unsigned int n;
            const unsigned char *b = dw2_wide_object(k, &n);
            if (b)
                h = fnv(h, b, n);
        }
    }
#else
    h = fnv_canon(h, maindata, 0x3e00);
    h = fnv_canon(h, group_info, 0x9f60);
    h = fnv_canon(h, gPlayerData, 0x30);
    if (unit_group)
        h = fnv_canon(h, unit_group, 145 * 5344);
#endif
    h = fnv(h, &dw2_rand_next, 4);
    write(fd, line, (unsigned int)snprintf(line, sizeof line, "%u %08x\n", waited_ticks, h));
    {   /* DW2_DIGESTDUMP=N: what tick N's hash was made of, to digest-N.bin beside the digest */
        static int at = -2;
        if (at == -2) {
            const char *e = getenv("DW2_DIGESTDUMP");
            at = e ? atoi(e) : -1;
        }
        if (at >= 0 && waited_ticks == (unsigned int)at) {
            char name[32];
            int d;
            snprintf(name, sizeof name, "digest-%d.bin", at);
            d = open(name, 0x241, 0644);
            if (d >= 0) {
                write(d, maindata, 0x3e00);
                write(d, group_info, 0x9f60);
                write(d, gPlayerData, 0x30);
                if (unit_group)
                    write(d, unit_group, 145 * 5344);
                write(d, &dw2_rand_next, 4);
                close(d);
            }
            /* and the words as the hash took them (dw2_canon_word), to find a word hashed raw that differs between
               runs although the raw dumps differ only by where memory lies */
            snprintf(name, sizeof name, "digest-%d.canon", at);
            d = open(name, 0x241, 0644);
            if (d >= 0) {
#if __SIZEOF_POINTER__ == 8
                int k;                      /* (the 64-bit program: the words hashed, in the 32-bit layout; the .bin
                                               above is this program's memory with the 32-bit sizes, for reading only) */
                for (k = 0; k < 4; k++) {
                    unsigned int n;
                    const unsigned char *b = dw2_wide_object(k, &n);
                    if (b)
                        write(d, b, n);
                }
#else
                canon_dump(d, maindata, 0x3e00);
                canon_dump(d, group_info, 0x9f60);
                canon_dump(d, gPlayerData, 0x30);
                if (unit_group)
                    canon_dump(d, unit_group, 145 * 5344);
#endif
                write(d, &dw2_rand_next, 4);
                close(d);
            }
        }
    }
}

#if __SIZEOF_POINTER__ == 8 && defined(DW2_HOST_WINDOWS)
static long long settle_start;
static unsigned int settle_overruns, settle_kept, settle_peak, settle_extended, deferred;
#endif

static void vblank_tick(void)
{
    static long long last_end, tick_start;
    in_tick = 1;
    tick_start = now_us();
    {
        int waited = game_waits;
        game_waits = 0;
        load_waits = 0;
        waited_ticks += (unsigned int)waited;
        digest(waited);
    }
    dw2_fpu_mode();
    dw2_fpe_arm();                             /* the interrupt handlers are game code: DW2_FPESITES surveys them too */
    vblank_count++;
    poke();
    {
        extern void dw2_mods_tick(void);        /* port/src/mods.c: the Modifications that are table contents */
        dw2_mods_tick();
    }
    if (!field_epoch)
        field_epoch = now_us() + 1400;          /* FIELD changes at the end of vertical blank, 1.4 ms after a tick */
    dw2_field_update();
    {   /* DW2_PEEK_BEFORE=N: the peek list also before the handlers of vertical blank N */
        static int pb = -2;
        if (pb == -2) {
            const char *e = getenv("DW2_PEEK_BEFORE");
            pb = e ? atoi(e) : -1;
        }
        if (pb >= 0 && (unsigned int)pb == vblank_count) {
            dw2_log("peek before the handlers:", 0);
            peek();
        }
    }
    if (lockstep > 0)
        field_set((int)((vblank_count + 1) & 1));     /* (lockstep: the field before the blank, as in its handlers) */
    run_handlers(2);
    run_handlers(3);
    if (lockstep > 0)
        field_set((int)(vblank_count & 1));           /* (and the new field after them) */
    {
        void r_send_settle(void);              /* render.c: the frame just sent is played before the game goes on */
#if __SIZEOF_POINTER__ == 8 && defined(DW2_HOST_WINDOWS)
        settle_start = now_us();
#endif
        r_send_settle();
    }
    dw2_draw_vsync();
    unit_probe();
    dw2_audio_tick();                          /* DW2_WAV without a host: the sound output, one field at a time */
    {   /* DW2_CRASHTEST=N: a fault in game code at vertical blank N; DW2_CRASHTEST=N,jump: a jump to nowhere there
           (the two ways a crash arrives: to try the crash log) */
        static int ct = -2, jump;
        if (ct == -2) {
            const char *e = getenv("DW2_CRASHTEST");
            ct = e ? atoi(e) : -1;
            for (; e && *e; e++)
                if (*e == ',')
                    jump = 1;
        }
        if (ct >= 0 && (unsigned int)ct == vblank_count) {
            dw2_log("DW2_CRASHTEST: crashing now, on purpose", 0);
            if (jump)
                ((void (*)(void))(volatile unsigned int)1)();
            *(volatile int *)4 = 0;
        }
    }
    {   /* DW2_BACKTRACE_AT=N[,M...]: where the game is at those vertical blanks (keeps running) */
        static char at[256];                    /* (a copy: the host's getenv reuses its buffers) */
        static int read;
        const char *p;
        if (!read) {
            const char *e = getenv("DW2_BACKTRACE_AT");
            int k;
            for (k = 0; e && e[k] && k < (int)sizeof at - 1; k++)
                at[k] = e[k];
            read = 1;
        }
        for (p = at; *p;) {
            unsigned int n = 0;
            while (*p >= '0' && *p <= '9')
                n = n * 10 + (unsigned int)(*p++ - '0');
            while (*p && (*p < '0' || *p > '9'))
                p++;
            if (n == vblank_count) {
                void *frames[64];
                int k = backtrace(frames, 64);
                dw2_log("backtrace at the requested vertical blank:", 0);
                backtrace_symbols_fd(frames, k, 2);
                peek();
            }
        }
    }
    timing_line();
#if __SIZEOF_POINTER__ == 8 && defined(DW2_HOST_WINDOWS)
    if ((settle_overruns || deferred) && vblank_count % 120 == 0) {
        char line[144];
        snprintf(line, sizeof line, "tick %u overruns %u kept after packet wait %u peak %u us extended %u deferred %u",
                 vblank_count, settle_overruns, settle_kept, settle_peak, settle_extended, deferred);
        dw2_log("battle clock: ", line);
        settle_overruns = settle_kept = settle_peak = settle_extended = deferred = 0;
    }
#endif
    last_end = now_us();
    dw2_times[6] += (unsigned int)(last_end - tick_start);
    dw2_times[7]++;
    in_tick = 0;
}

/* Step 10.2: the vertical blank without an interrupt. Until 2026-12-02 a 60 Hz timer signal (SIGALRM; signals.c
   on Windows) stopped the game's thread wherever it was and ran the handlers on its stack. Now the game's thread
   runs them itself, at the places it waits: dw2_pc_idle (wait_vsync and the like), r_vsync (dw2_vblank_wait),
   the disc reads (cdvd.c) and the movie's frame wait (movie.c). A poll runs one tick for every field boundary
   passed since the last one ended, back to back (the game counts them: giVSyncCnt, the play time), but not the
   boundaries that passed while a handler ran: the PS2's interrupt controller drops a vertical blank that arrives
   during its handler, and so did the signal model. A short overrun during the PC-only wait after the handlers
   can leave one boundary due for the next game wait in a native 240 Hz battle. If exactly two blanks are already
   due at such a wait, the game can consume them in separate polls. In lockstep a poll gives a blank only to a wait, at most one a
   field. Work that runs for several fields without a poll shows as a late poll (DW2_LATELOG=1 logs where).
   What the signal could interrupt and a poll cannot is code between waits; the game disables interrupts there
   anyway (EE_DI) or does nothing that a handler reads half-done (the lockstep runs, which deliver only at waits,
   repeat exactly). */
static long long vb_due;                 /* the next field boundary (real time) */
static dw2_pthread_t vb_thread;            /* the game's thread (the one that adds the handlers): the only one that polls */
dw2_pthread_t pthread_self(void);
void dw2_vblank_poll(void)
{
    long long t;
    int n = 0;
    if (in_tick || (vb_thread && pthread_self() != vb_thread))
        return;
    t = now_us();
    if (!vb_due)
        vb_due = t + FIELD_US;
    if (t < vb_due)
        return;
    if (lockstep < 0)
        lockstep = getenv("DW2_LOCKSTEP") != 0;
    if (lockstep > 0) {
        if (!lockstep_hold()) {             /* a wait, and no transfer the game waits for */
            vblank_tick();
            vb_due += FIELD_US;
            if (vb_due < t)
                vb_due = t;
        }
        return;
    }
    {
        long long late = (t - vb_due) / FIELD_US;   /* boundaries passed before this one */
        static int latelog = -1;
        if (latelog < 0)
            latelog = getenv("DW2_LATELOG") != 0;
        if (late >= 6 && latelog && (handler_head || handler_tail)) {   /* (not at the start: no handler yet) */
            static int told;
            char line[96];
            if (told++ < 40) {
                snprintf(line, sizeof line, "%d fields without a poll, ended at %p", (int)late,
                         __builtin_return_address(0));
                dw2_log("vblank: ", line);
            }
        }
        if (late > 30)
            vb_due = t - (t - vb_due) % FIELD_US;    /* a stall (a debugger, a dragged window): one blank for it */
    }
#if __SIZEOF_POINTER__ == 8 && defined(DW2_HOST_WINDOWS)
    int waited = game_waits && !load_waits;
#endif
    while (vb_due <= t && n++ < 32) {
        vblank_tick();
        vb_due += FIELD_US;
#if __SIZEOF_POINTER__ == 8 && defined(DW2_HOST_WINDOWS)
        /* Two callbacks in a single wait would send the same battle
           snapshot twice, then skip the following camera sample. Let
           the game build the next snapshot before the second callback. */
        if (n == 1 && vb_due <= t && waited && dw2_scene_recent(vblank_count)) {
            long long next = dw2_scene_defer_second(vb_due, t, now_us(), FIELD_US);
            if (next) {
                vb_due = next;
                ++deferred;
                return;
            }
        }
#endif
    }
    t = now_us();
#if __SIZEOF_POINTER__ == 8 && defined(DW2_HOST_WINDOWS)
    /* On the PC the game also waits for the drawing thread after both
       interrupt handlers return. If a wait spans two boundaries, drop
       the older one. Leave at most one due at the current time, so the
       next deadline stays a full field away. The game consumes the blank
       after the usual packet ownership barrier, never in this callback. */
    if (vb_due <= t && dw2_scene_recent(vblank_count)) {
        unsigned int slip = (unsigned int)(t - vb_due);
        ++settle_overruns;
        if (slip > settle_peak) settle_peak = slip;
        if (dw2_scene_keep_blank(vb_due, settle_start, t, FIELD_US, waited && n == 1)) {
            ++settle_kept;
            if (slip >= FIELD_US / 2) ++settle_extended;
            vb_due = t;
            return;
        }
    }
#endif
    while (vb_due <= t)                         /* (boundaries during the handlers are dropped) */
        vb_due += FIELD_US;
}

/* sleep until the next field boundary (at most 2 ms at a time, so a waiting loop looks at its flag again) */
static void vblank_nap(void)
{
    long long t0 = now_us(), left = vb_due - t0;
    struct dw2_timespec nap = { 0, 200000 };
#if __SIZEOF_POINTER__ == 8 && defined(DW2_HOST_WINDOWS)
    /* A short Windows timer can wake several hundred microseconds
       late. Only guard the last part of a real battle wait. Recheck
       the game flag and the clock on each return to the caller. */
    if (left > 0 && left <= 2500 && !lockstep && game_waits && !load_waits &&
        dw2_scene_recent(vblank_count)) {
        if (left <= 500) {
            __builtin_ia32_pause();
            return;
        }
        left -= 500;
    }
#endif
    if (left > 2000) left = 2000;
    if (left > 200) nap.tv_nsec = (long)(left * 1000);
    nanosleep(&nap, 0);
    nap_us += (unsigned int)(now_us() - t0);
}

/* wait for the next vertical blank: its handlers have run when this returns (r_vsync) */
void dw2_vblank_wait(void)
{
    unsigned int start = vblank_count;
    while (vblank_count == start) {
        game_waits = 1;                       /* (lockstep: a wait for a blank, which it lets through) */
        dw2_vblank_poll();
        if (vblank_count == start)
            vblank_nap();
    }
}

/* The watchdog has its own signal (SIGPROF, CPU time), so it also fires inside a stuck interrupt handler. */
static void watchdog(int sig)
{
    void *frames[64];
    int n = backtrace(frames, 64);
    (void)sig;
    dw2_log(in_tick ? "watchdog (inside the vblank handler): backtrace" : "watchdog: backtrace", 0);
    backtrace_symbols_fd(frames, n, 2);
    _exit(3);
}

/* DW2_PROFILE=1: sample the running thread's EIP 250 times per CPU second; on SIGTERM (the end of a timed run)
   print the 1500 busiest 64-byte code ranges with their symbols. */
#define PROF_BINS 65536
static __UINTPTR_TYPE__ *prof_addr;
static unsigned int *prof_count, prof_total;   /* outside the emulated RAM (dw2_big_alloc) */
void *dw2_big_alloc(unsigned int size);

static void prof_sample(int sig, void *info, void *context)
{
#if __SIZEOF_POINTER__ == 8
    __UINTPTR_TYPE__ eip = ((__UINTPTR_TYPE__ *)((char *)context + 40))[16] & ~(__UINTPTR_TYPE__)63;     /* (x86-64: RIP) */
    unsigned int h = (unsigned int)(eip >> 6) * 2654435761u >> 16, i;
#else
    unsigned int eip = ((unsigned int *)((char *)context + 20))[14] & ~63u, h = (eip >> 6) * 2654435761u >> 16, i;
#endif
    (void)sig;
    (void)info;
    for (i = 0; i < 64; i++, h = (h + 1) & (PROF_BINS - 1))
        if (prof_addr[h] == eip || !prof_addr[h]) {
            prof_addr[h] = eip;
            prof_count[h]++;
            prof_total++;
            return;
        }
}

static void prof_report(int sig)
{
    int n, i, best;
    (void)sig;
    dw2_log("profile: busiest code ranges (samples, address):", 0);
    for (n = 0; n < 1500; n++) {
        void *frame[1];
        char line[16];
        unsigned int c;
        int d, k = 0;
        best = -1;
        for (i = 0; i < PROF_BINS; i++)
            if (prof_count[i] && (best < 0 || prof_count[i] > prof_count[best]))
                best = i;
        if (best < 0)
            break;
        c = prof_count[best];
        for (d = 1000000; d; d /= 10)
            if (c / d || d == 1 || k) line[k++] = (char)('0' + (c / d) % 10);
        line[k] = 0;
        dw2_log("  ", line);
        frame[0] = (void *)prof_addr[best];
        backtrace_symbols_fd(frame, 1, 2);
        prof_count[best] = 0;
    }
    _exit(0);
}

struct dw2_sigaction_p {
    void (*action)(int, void *, void *);
    unsigned int mask[32];
    int flags;
    void (*restorer)(void);
};
int sigaction(int sig, const struct dw2_sigaction_p *act, struct dw2_sigaction_p *old);

__attribute__((constructor(102))) static void dw2_platform_init(void)
{
    struct dw2_itimerval t;
    const char *w = getenv("DW2_WATCHDOG");
#ifdef DW2_HOST_WINDOWS
    /* (both are signals of the Linux program; the Windows host has its own profiler, DW2_HOSTPROFILE, and its
       status line, DW2_HOSTSTATUS, says where a stuck game thread is) */
    if (w || getenv("DW2_PROFILE"))
        dw2_log("DW2_WATCHDOG and DW2_PROFILE: the Linux program's (on Windows: DW2_HOSTPROFILE, DW2_HOSTSTATUS)", 0);
    (void)watchdog; (void)prof_sample; (void)prof_report;
#else
    if (getenv("DW2_PROFILE")) {
        struct dw2_sigaction_p sa;
        prof_addr = dw2_big_alloc(PROF_BINS * sizeof *prof_addr);
        prof_count = dw2_big_alloc(PROF_BINS * 4);
        struct dw2_itimerval d;
        int i;
        for (i = 0; i < 32; i++) sa.mask[i] = 0;
        sa.action = prof_sample;
        sa.flags = 4 | 0x10000000;            /* SA_SIGINFO | SA_RESTART */
        sa.restorer = 0;
        sigaction(27, &sa, 0);                /* SIGPROF */
        signal(15, prof_report);              /* SIGTERM */
        d.interval.tv_sec = 0;
        d.interval.tv_usec = 4000;
        d.value = d.interval;
        setitimer(2, &d, 0);
        w = 0;
    }
    if (w) {
        struct dw2_itimerval d;
        d.interval.tv_sec = d.interval.tv_usec = 0;
        d.value.tv_sec = atoi(w);
        d.value.tv_usec = 0;
        signal(27, watchdog);                 /* SIGPROF */
        setitimer(2, &d, 0);                  /* ITIMER_PROF */
    }
#endif
    (void)t;                                  /* (no timer signal: the game's waits run the blanks, dw2_vblank_poll) */
    if (getenv("DW2_LOCKSTEP")) {
        /* The signal model's first tick came 16 ms after the start, before the game waited for anything or added
           a handler: in lockstep, one blank no wait asked for, which set the count and the field to 1. Every
           lockstep run until Step 10.2 has it, and the frame parity follows it (without it the Free Mode run
           differs from tick 5225: the blank lists of the two models are otherwise the same, all 830 logged). So
           lockstep starts where that tick left it. */
        vblank_count = 1;
        field_set(1);
    }
    {
        dw2_pthread_t th;
        pthread_create(&th, 0, gs_clock, 0);
    }
}

int AddIntcHandler(int cause, int (*fn)(int), int next)
{
    int i;
    if (!vb_thread)
        vb_thread = pthread_self();           /* (the game's thread: the blanks run on it, dw2_vblank_poll) */
    for (i = 0; i < DW2_MAX_HANDLERS; i++)
        if (!handlers[i].used) {
            handlers[i].cause = cause;
            handlers[i].fn = fn;
            handlers[i].order = next == 0 ? --handler_head : ++handler_tail;
            handlers[i].used = 1;
            return i + 1;
        }
    return -1;
}

int RemoveIntcHandler(int cause, int id)
{
    (void)cause;
    if (id >= 1 && id <= DW2_MAX_HANDLERS)
        handlers[id - 1].used = 0;
    return 0;
}

int EnableIntc(int cause)
{
    int was = (intc_mask >> cause) & 1;
    intc_mask |= 1u << cause;
    return !was;
}

int DisableIntc(int cause)
{
    int was = (intc_mask >> cause) & 1;
    intc_mask &= ~(1u << cause);
    return was;
}

/* (FlushCache and iFlushCache: no caller since native plan Step 9.3; the game's calls are PS2-only) */

/* ---------------------------------------------------------------- GS */

unsigned int dw2_vblanks(void) { return vblank_count; }

/* the game waits for the next vertical blank (sceGsSyncV on the PS2): the field shown then */
int r_vsync(void)
{
    dw2_vblank_wait();
    return display_field;
}

/* mode 0: wait until PATH1-3 are idle (the VIF1 and GIF channels have ended; the VU1 programs run inside the
   VIF1 transfer) and the GS has drawn what it was given; mode 1: report whether the DMA paths are busy. The
   GS draws from a queue on its own thread (render_gpu.c), so transfers end at PS2 speed. */
void r_send_wait(int chan);
int r_send_busy(int chan);
void dw2_draw_drain(void);
unsigned int dw2_sync_last[6];         /* the last wait that waited: began this long after its VIF1 transfer did, the
                                          transfer's length, the wait's, and from the transfer's start to the wait's end */
unsigned int dw2_sync_stats[4];        /* calls, microseconds inside, microseconds between calls (render_gpu.c reports) */
int r_sync(int mode)
{
    static long long left;
    long long t0;
    int bad;
    if (mode)
        return r_send_busy(0) || r_send_busy(1);
    t0 = now_us();
    dw2_sync_stats[0]++;
    if (left)
        dw2_sync_stats[2 + (dw2_sync_stats[0] & 1)] += (unsigned int)(t0 - left);
    r_send_wait(0);
    r_send_wait(1);
    bad = 0;
    dw2_sync_last[4] = (unsigned int)(now_us() - t0);      /* (of the wait: for the transfers; the rest for the GS) */
    if (!bad)
        dw2_draw_drain();                /* and the GS has drawn everything (render_gpu.c's queue) */
    left = now_us();
    dw2_sync_stats[1] += (unsigned int)(left - t0);
    if (left - t0 > 300) {             /* a wait that waited: for the VIF1 transfer that has just ended */
        extern unsigned int r_send_last[2];
        dw2_sync_last[0] = (unsigned int)t0 - r_send_last[0];
        dw2_sync_last[1] = r_send_last[1];
        dw2_sync_last[2] = (unsigned int)(left - t0);
        dw2_sync_last[3] = (unsigned int)left - r_send_last[0];
        dw2_sync_last[5] = dw2_sync_last[4];
    }
    return bad ? -1 : 0;
}
/* The rest of the display set-up (the game's double buffers, the display's mode): port/src/display.c. */

/* ---------------------------------------------------------------- DMA, VIF, VU */

/* (sceDmaGetChan, sceDmaReset, sceDmaPause and the sceDev* resets went with their callers: the game sends a frame
   with render.c's r_send and has no DMA controller, VIF or VU to reset; lane native-libs) */

/* ---------------------------------------------------------------- SIF / IOP */

void sceSifInitRpc(unsigned int mode) { (void)mode; }
int sceSifRebootIop(const char *image) { (void)image; return 1; }
int sceSifSyncIop(void) { return 1; }
int sceSifLoadModule(const char *path, int argc, const char *args) { (void)path; (void)argc; (void)args; return 1; }
/* (no IOP heap: InitSnd names the sound banks' area itself under the PC switch; native plan, step 8) */


/* DW2_LOCKSTEP: a disc read takes a vertical blank for every 24 sectors (cdvd.c, sceCdRead), as a read takes time
   on the PS2. A loading screen then sees as many blanks however fast the PC reads, and a run repeats through it.
   (Real time: a read is also a place where the blanks due are run, dw2_vblank_poll.) */
void dw2_lockstep_read(unsigned int sectors)
{
    static unsigned int acc;
    if (lockstep < 0)
        lockstep = getenv("DW2_LOCKSTEP") != 0;
    if (in_tick)
        return;
    if (lockstep <= 0) {
        dw2_vblank_poll();                    /* (real time: the blanks due while the game loads) */
        return;
    }
    acc += sectors;
    while (acc >= 24) {
        long long t0 = now_us();
        acc -= 24;
        load_waits = 1;
        while (load_waits && now_us() - t0 < 30000000) {  /* (a busy machine can take seconds to give it) */
            dw2_vblank_poll();
            if (load_waits)
                vblank_nap();
        }
        if (load_waits) {
            static int told;
            if (told++ < 5)
                dw2_log("lockstep: ", "a disc read went on without its blank after 30 s");
        }
        load_waits = 0;
    }
}
