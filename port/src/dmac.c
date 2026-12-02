/* port/src/dmac.c: the EE DMA controller (PC build only).

   The game and the GS library program DMA channels through their registers (mapped at their PS2 addresses
   by ps2mem.c) and poll CHCR.STR until a transfer ends. A background thread does what the DMAC does: when a
   channel's STR bit is set it runs the transfer, giving each block of quadwords to that channel's consumer,
   then clears STR and QWC and raises the channel's bit in D_STAT.

   Modes (CHCR.MOD): 0 normal (QWC quadwords from MADR), 1 source chain (DMAtags: refe cnt next ref refs call ret
   end, with TTE for the VIF channels), 2 interleave (treated as normal). Consumers: channel 1 (VIF1) and 2 (GIF)
   feed port/src/gs.c (VIF1 front end and software GS); the weak versions here only count. */
#include "ps2mem.h"

typedef unsigned int dw2_size_t;
typedef unsigned long dw2_pthread_t;
int pthread_create(dw2_pthread_t *t, const void *attr, void *(*fn)(void *), void *arg);
struct dw2_timespec { long tv_sec, tv_nsec; };
int nanosleep(const struct dw2_timespec *req, struct dw2_timespec *rem);
long long dw2_now_us(void);
extern unsigned int dw2_times[8];
unsigned int dw2_vif1_chain[2];     /* the last VIF1 transfer: when it began (microseconds, low word) and how long it took */
/* A short wait between threads: spin first (the other side is usually microseconds away), then sleep. A 20 us
   nanosleep takes far longer than 20 us (timer slack; half a millisecond on Windows; more in a virtual machine),
   and the renderer waits like this many times per frame. The spin is kept to about a tenth of a millisecond: a
   thread with nothing to do spins that long each time its work ends, and thirty thousand turns were a
   millisecond of a whole core, sixty times a second, for each thread. */
#define SPINS 3000u
/* The naps grow while nothing happens: the given length, then twice that, up to half a millisecond. A thread with
   nothing to do then wakes two thousand times a second instead of fourteen thousand (Linux gives a 20 us nap
   back after about 70 us; Windows gives any short nap back after half a millisecond already). */
#define NAP_MAX 500000
static __inline__ void nap_grown(const struct dw2_timespec *nap, unsigned int naps)
{
    struct dw2_timespec t = *nap;
    t.tv_nsec = naps < 6 ? nap->tv_nsec << naps : NAP_MAX;
    if (t.tv_nsec > NAP_MAX)
        t.tv_nsec = NAP_MAX;
    nanosleep(&t, 0);
}
static __inline__ void relax(unsigned int *spins, const struct dw2_timespec *nap)
{
    if (++*spins < SPINS) {
        __asm__ volatile("pause");
        return;
    }
    nap_grown(nap, *spins - SPINS);
}
int pthread_sigmask(int how, const void *set, void *old);
void dw2_log(const char *a, const char *b);
void dw2_gs_poll(void);
void dw2_field_update(void);
void dw2_fpu_mode(void);
char *getenv(const char *name);

#define CHCR 0x00
#define MADR 0x10
#define QWC 0x20
#define TADR 0x30
#define ASR0 0x40
#define ASR1 0x50
#define D_STAT 0x1000e010u

static const unsigned int base[10] = {
    0x10008000u, 0x10009000u, 0x1000a000u, 0x1000b000u, 0x1000b400u,
    0x1000c000u, 0x1000c400u, 0x1000c800u, 0x1000d000u, 0x1000d400u };

extern unsigned int dw2_gs_path;
static volatile unsigned int start_seq[10], start_counter;   /* start order of running channels */
unsigned int dw2_dma_qwords[10];       /* transferred per channel, for development reports */

/* Where a channel's data goes. The GIF and VIF1 consumers become the renderer's input (phase 5). */
void dw2_gif_data(const void *qw, unsigned int count) __attribute__((weak));
void dw2_vif1_data(const void *qw, unsigned int count, int tte) __attribute__((weak));
void dw2_vif0_data(const void *qw, unsigned int count, int tte) __attribute__((weak));
void dw2_vif0_data(const void *qw, unsigned int count, int tte) { (void)qw; (void)count; (void)tte; }
void dw2_gif_data(const void *qw, unsigned int count) { (void)qw; (void)count; }
void dw2_vif1_data(const void *qw, unsigned int count, int tte) { (void)qw; (void)count; (void)tte; }
/* gs.c: the VIF1 data that follows comes from a `ref` tag's address (0: from the chain's own packets) */
void dw2_gs_source(unsigned int address, unsigned int qwc) __attribute__((weak));
void dw2_gs_source(unsigned int address, unsigned int qwc) { (void)address; (void)qwc; }

static unsigned int vif1_ref;              /* the data being delivered is a ref tag's */

/* The renderer's places in the GIF channel (port/src/gslib.c): a quadword naming a recorded piece, at an address
   of 0x40000000 and up that only this file knows */
static unsigned int places[256][4] __attribute__((aligned(16)));
static unsigned int places_next;
unsigned int dw2_dma_place(unsigned int piece)
{
    unsigned int k = places_next++ & 255;
    places[k][0] = 0; places[k][1] = 0; places[k][2] = 0x4457324au; places[k][3] = piece;
    return 0x40000000u | k << 4;
}

static const void *addr(unsigned int a)
{
    if (a & 0x80000000u)               /* SPR bit: scratchpad */
        return (const void *)(0x70000000u + (a & 0x3fffu));
    if ((a & 0xf0000000u) == 0x40000000u)
        return places[(a >> 4) & 255];
    return (const void *)(a & 0x01ffffffu);
}

/* DW2_GSCENSUS: the address of the data being handed on (vu.c counts the programs it starts by it; gs.c, through
   dw2_gs_source, the primitives and transfers) */
unsigned int dw2_census_src;
int dw2_census_on = -1;
static unsigned int dma_sender[10];     /* DW2_GSCENSUS=sender: the game code that called sceDmaSend, per channel */
static unsigned int dma_tick[10];       /* (sceDmaSend: DW2_TICKSHOTS) */
void dw2_gs_tick(unsigned int tick);
/* where the DMA thread is (dw2_dma_wait's report): the data it delivers, how many deliveries so far, the MARK it
   is in (native_model.c) and whether it is inside it */
volatile unsigned int dw2_dma_at[4];
int r_list_play(unsigned int tag, int ch);
void r_list_seen(unsigned int kind, unsigned int a, unsigned int b);
void r_list_check_end(void);
void r_gif_events(const unsigned int *q, unsigned int n, void (*fn)(unsigned int, unsigned int, unsigned int));
extern int dw2_src_marked;                  /* (render.c: a reference's data came last) */
extern int dw2_list_checking;               /* (render.c: DW2_LIST=check compares this transfer) */
static void deliver(int ch, unsigned int madr, unsigned int qwc)
{
    dw2_dma_at[0] = madr;
    dw2_dma_at[1]++;
    if (!qwc)
        return;
    if (dw2_census_on < 0)
        dw2_census_on = getenv("DW2_GSCENSUS") != 0 || getenv("DW2_CHAINDUMP") != 0;
    if (dw2_census_on && (ch == 1 || ch == 2)) {
        static int by_sender = -1;
        if (by_sender < 0) {
            const char *e = getenv("DW2_GSCENSUS");
            by_sender = e && e[0] == 's';
        }
        dw2_census_src = by_sender ? dma_sender[ch] : madr & 0x81ffffffu;
    }
    if (ch == 1 && (dw2_src_marked || vif1_ref)) {      /* what the GS draws from here on is drawn from this data */
        dw2_gs_source(vif1_ref ? madr & 0x01ffffffu : 0, qwc);
        r_list_seen(5, vif1_ref ? madr & 0x01ffffffu : 0, vif1_ref ? qwc : 0);
        dw2_src_marked = vif1_ref;
    }
    dw2_dma_qwords[ch] += qwc;
    if (ch == 2 && qwc == 1) {                  /* the renderer's place in the GIF channel's chain (port/src/render.c) */
        const unsigned int *w = (const unsigned int *)addr(madr);
        if (w[0] == 0 && w[1] == 0 && w[2] == 0x4457324au) {
            void dw2_render_play(unsigned int imm);
            r_list_seen(4, w[3], 0);
            dw2_render_play(w[3]);
            return;
        }
    }
    if (ch == 2) {
        dw2_gs_path = 3;
        if (dw2_list_checking)
            r_gif_events((const unsigned int *)addr(madr), qwc, r_list_seen);
        dw2_gif_data(addr(madr), qwc);
        dw2_gs_path = 0;
    }
    else if (ch == 1)
        dw2_vif1_data(addr(madr), qwc, 0);
    else if (ch == 0)
        dw2_vif0_data(addr(madr), qwc, 0);
}

static void run_normal(int ch)
{
    unsigned int b = base[ch];
    deliver(ch, DW2_REG32(b + MADR), DW2_REG32(b + QWC) & 0xffff);
    DW2_REG32(b + MADR) += (DW2_REG32(b + QWC) & 0xffff) * 16;
    DW2_REG32(b + QWC) = 0;
}

/* DW2_DMATAGS=N: the tags of the VIF1 chains of three transfers from vertical blank N on, to dmatags.txt (transfer,
   tag id, the tag's address, its address field, its quadword count) */
static int tags_fd = -1;
static unsigned int tags_run;
unsigned int dw2_vblanks(void);
int atoi(const char *s);
int snprintf(char *out, unsigned int size, const char *format, ...);
int open(const char *path, int flags, ...);
long write(int fd, const void *buf, unsigned int n);
int close(int fd);

static void run_chain(int ch)
{
    unsigned int b = base[ch], chcr = DW2_REG32(b + CHCR);
    unsigned int tadr = DW2_REG32(b + TADR), asr[2], asp = 0;
    int tte = (chcr >> 6) & 1, guard = 0;
    if (ch == 1) {
        static int from = -2;
        if (from == -2) {
            const char *e = getenv("DW2_DMATAGS");
            from = e ? atoi(e) : -1;
        }
        if (from >= 0 && (int)dw2_vblanks() >= from && tags_fd != 0) {
            if (tags_fd < 0)
                tags_fd = open("dmatags.txt", 0x241, 0644);
            if (++tags_run > 3) {
                close(tags_fd);
                tags_fd = 0;
            }
        }
    }
    /* a pending QWC from MADR is sent first, as the DMAC does when STR is set with QWC != 0 */
    if (DW2_REG32(b + QWC) & 0xffff)
        run_normal(ch);
    if ((ch == 1 || ch == 2) && r_list_play(tadr, ch)) {     /* the packet's command list (render.c) */
        DW2_REG32(b + QWC) = 0;
        return;
    }
    while (guard++ < 1000000) {
        const unsigned int *tag = (const unsigned int *)addr(tadr);
        unsigned int qwc = tag[0] & 0xffff, id = (tag[0] >> 28) & 7, a = tag[1], irq = tag[0] >> 31;
        if (ch == 1 && tags_fd > 0) {
            char line[48];
            int k = snprintf(line, sizeof line, "%u %x %07x %07x %u\n", tags_run, id, tadr & 0x1ffffff, a & 0x1ffffff, qwc);
            write(tags_fd, line, (unsigned int)k);
        }
        if (tte && ch == 1)
            dw2_vif1_data(tag, 1, 1);  /* the tag's upper 64 bits are VIF codes */
        else if (tte && ch == 0)
            dw2_vif0_data(tag, 1, 1);
        switch (id) {
        case 0:  /* refe */
            deliver(ch, a, qwc);
            tadr += 16;
            goto done;
        case 1:  /* cnt */
            deliver(ch, tadr + 16, qwc);
            tadr = tadr + 16 + qwc * 16;
            break;
        case 2:  /* next */
            deliver(ch, tadr + 16, qwc);
            tadr = a;
            break;
        case 3:  /* ref */
        case 4:  /* refs */
            vif1_ref = 1;
            deliver(ch, a, qwc);
            vif1_ref = 0;
            tadr += 16;
            break;
        case 5:  /* call */
            deliver(ch, tadr + 16, qwc);
            if (asp < 2)
                asr[asp++] = tadr + 16 + qwc * 16;
            tadr = a;
            break;
        case 6:  /* ret */
            deliver(ch, tadr + 16, qwc);
            if (!asp) {
                tadr = tadr + 16 + qwc * 16;
                goto done;
            }
            tadr = asr[--asp];
            break;
        default: /* end */
            deliver(ch, tadr + 16, qwc);
            tadr = tadr + 16 + qwc * 16;
            goto done;
        }
        if (irq && (chcr & 0x80))     /* TIE with an IRQ tag stops the transfer */
            break;
    }
done:
    DW2_REG32(b + TADR) = tadr;
    if (ch == 1 || ch == 2)
        r_list_check_end();
    DW2_REG32(b + QWC) = 0;
}

/* DW2_TRACE containing "dma": each transfer start as "ch chcr madr qwc tadr tag0 tag1" */
static void trace_start(int ch, unsigned int chcr)
{
    static int on = -1;
    static const char hx[] = "0123456789abcdef";
    unsigned int b = base[ch], v[7], i;
    char line[96];
    int k = 0, d;
    if (on < 0) {
        const char *t = getenv("DW2_TRACE");
        on = 0;
        for (; t && *t; t++)
            if (t[0] == 'd' && t[1] == 'm' && t[2] == 'a')
                on = 1;
    }
    if (!on || ch == 2)
        return;
    v[0] = (unsigned int)ch; v[1] = chcr; v[2] = DW2_REG32(b + MADR); v[3] = DW2_REG32(b + QWC); v[4] = DW2_REG32(b + TADR);
    v[5] = ((const unsigned int *)addr(v[4]))[0]; v[6] = ((const unsigned int *)addr(v[4]))[1];
    for (i = 0; i < 7; i++) {
        for (d = 28; d >= 0; d -= 4) line[k++] = hx[(v[i] >> d) & 15];
        line[k++] = ' ';
    }
    line[k] = 0;
    dw2_log("dma: ", line);
}

static volatile int dmac_running;           /* the channel the thread is transferring + 1, or 0 (dw2_dma_wait's report) */
static volatile long long dmac_since;

static void *dmac_thread(void *arg)
{
    struct dw2_timespec nap = { 0, 20000 };
    unsigned int all[32];
    int i;
    (void)arg;
    /* signals (the vertical blank, the watchdog, crashes of the game thread) go to the game's thread: the
       interrupt handlers are game code and must not run here */
    for (i = 0; i < 32; i++)
        all[i] = 0xffffffffu;
    all[0] &= ~(1u << (27 - 1));                 /* SIGPROF stays: the profiler and the watchdog are port code */
    pthread_sigmask(0, all, 0);                  /* SIG_BLOCK */
    dw2_fpu_mode();                              /* the EE's float rounding (VU1 runs on this thread) */
    for (;;) {
        static unsigned int idle;
        int ch, next = -1;
        /* the started channel that was started first: the GS sees the paths' data in the order the game
           started them (main_callback sends the draw environment and clear on GIF before the scene on VIF1) */
        for (ch = 0; ch < 10; ch++) {
            unsigned int chcr = DW2_REG32(base[ch] + CHCR);
            if (!(chcr & 0x100))
                continue;                  /* (its order number may be set already: dw2_dma_order, just before STR) */
            if (!start_seq[ch])
                start_seq[ch] = __sync_add_and_fetch(&start_counter, 1);   /* started by a plain register write */
            if (next < 0 || start_seq[ch] < start_seq[next])
                next = ch;
        }
        if (next >= 0) {
            unsigned int b = base[next], chcr = DW2_REG32(b + CHCR);
            trace_start(next, chcr);
            if (dma_tick[next]) {
                dw2_gs_tick(dma_tick[next] - 1);
                dma_tick[next] = 0;
            }
            {
                long long t0 = dw2_now_us();
                dmac_running = next + 1;
                dmac_since = t0;
                if (((chcr >> 2) & 3) == 1)
                    run_chain(next);
                else
                    run_normal(next);
                dmac_running = 0;
                if (next == 1 || next == 2)
                    dw2_times[next - 1] += (unsigned int)(dw2_now_us() - t0);
                if (next == 1) {
                    dw2_vif1_chain[0] = (unsigned int)t0;
                    dw2_vif1_chain[1] = (unsigned int)(dw2_now_us() - t0);
                }
            }
            start_seq[next] = 0;
            DW2_REG32(b + CHCR) = DW2_REG32(b + CHCR) & ~0x100u;
            DW2_REG32(D_STAT) |= 1u << next;
            dw2_field_update();
            idle = 0;
            continue;
        }
        if (++idle < SPINS) {
            __asm__ volatile("pause");
            continue;
        }
        dw2_field_update();            /* GS CSR FIELD follows real time (platform.c) */
        nap_grown(&nap, idle - SPINS);
    }
    return 0;
}

__attribute__((constructor(103))) static void dw2_dmac_init(void)
{
    dw2_pthread_t t;
    if (pthread_create(&t, 0, dmac_thread, 0))
        dw2_log("cannot start the DMA controller thread", 0);
}

/* The DMA library calls the game uses directly: sceDmaSend starts the channel the way the library does. */
/* wait until a channel's transfer has ended (the library's dma_wait_stop). The library gives up after a count and
   the game then starts the channel again; here that would restart a transfer the DMA thread is still in the
   middle of (on 2026-12-01 a German soak run that did so drew garbage: thousands of textures in one tick). So
   the wait goes on, and every 6 seconds of it says where the DMA and GS threads are. */
void dw2_gs_queue_state(unsigned int *v);
int dw2_dma_wait(unsigned int b)
{
    struct dw2_timespec nap = { 0, 20000 };
    unsigned int spins = 0;
    int n = 0;
    extern volatile int dw2_dma_waiting;     /* (platform.c: lockstep holds the blank meanwhile) */
    int was = dw2_dma_waiting;
    dw2_dma_waiting = 1;
    while (DW2_REG32(b + CHCR) & 0x100u) {
        if (++spins < SPINS) {
            __asm__ volatile("pause");
            continue;
        }
        if (++n % 12000 == 0) {        /* about 6 seconds of naps */
            char line[240];
            unsigned int g[2];
            int run = dmac_running;
            long long since = dmac_since;
            dw2_gs_queue_state(g);
            snprintf(line, sizeof line, "%x for %d s; the DMA thread %s%d for %d ms (delivering %x, %u so far; MARK "
                     "%04x, %s); the GS queue %u quadwords, the GS thread %u ms in a chunk", b, n / 2000,
                     run ? "in channel " : "idle, ", run ? run - 1 : 0, run ? (int)((dw2_now_us() - since) / 1000) : 0,
                     dw2_dma_at[0], dw2_dma_at[1], dw2_dma_at[2] & 0xffff, dw2_dma_at[3] ? "inside it" : "done", g[0],
                     g[1]);
            dw2_log("DMA channel does not terminate: ", line);
        }
        dw2_field_update();
        nap_grown(&nap, spins - SPINS);
    }
    dw2_dma_waiting = was;
    return 0;
}

/* A channel is about to be started (its transfer has ended: dw2_dma_wait): its place in the order of starts. The
   thread above gives a channel it finds started without one the next number, which is the order it noticed them
   in, not the order the game started them. main_callback sends the draw environment (the turn to the other buffer
   and its clear, sceGsPutDrawEnv on the GIF channel) and then the scene (sceDmaSend on VIF1); without a number
   from the first, the scene usually ran first and was drawn into the buffer just put on display, and the turn
   and the clear came after it. */
void dw2_dma_order(unsigned int b)
{
    int ch;
    for (ch = 0; ch < 10; ch++)
        if (base[ch] == b)
            start_seq[ch] = __sync_add_and_fetch(&start_counter, 1);
}

void sceDmaSend(void *chan, void *tag)
{
    unsigned int b = (unsigned int)chan;
    {
        int ch;
        for (ch = 0; ch < 10; ch++)
            if (base[ch] == b)
                dma_sender[ch] = (unsigned int)__builtin_return_address(0);
    }
    dw2_dma_wait(b);                       /* a send never overwrites a transfer in progress */
    {   /* the lockstep tick it was sent at, which the GS thread learns from the queue when the transfer starts */
        unsigned int dw2_script_clock(void);
        int ch;
        for (ch = 0; ch < 10; ch++)
            if (base[ch] == b)
                dma_tick[ch] = dw2_script_clock() + 1;
    }
    dw2_dma_order(b);
    DW2_REG32(b + QWC) = 0;
    DW2_REG32(b + TADR) = (unsigned int)tag & 0x8fffffffu;
    /* chain mode and STR; TTE and TIE stay as the caller set them (VIF chains carry codes in their tags) */
    DW2_REG32(b + CHCR) = (DW2_REG32(b + CHCR) & 0xffff00c0u) | 0x105u;
}

/* After the vertical-blank handlers (platform.c): the frame main_callback has just sent is let end before the
   game's thread goes back to building the next one. On the PS2 a frame's transfer always ended early in the next
   frame, before the game came back to the buffers it reads (the unit slots, the text printer's letters, the effect
   packets, the 2D buffers: one copy each, written again every frame). Here the DMA thread can run late on a busy
   machine, and then read what the game is half-way through writing again: garbage formats and coordinates reached
   the GS (more than 4096 textures in a tick, the Japanese stage select and a European battle, 2026-12-01). The wait
   ends after a second at most, and says so, so that a transfer that waits on something else cannot hold the game. */
void dw2_dma_settle(void)
{
    static const unsigned int chans[2] = { 0x10009000u, 0x1000a000u };   /* VIF1, GIF */
    long long until = dw2_now_us() + 1000000;
    struct dw2_timespec nap = { 0, 20000 };
    unsigned int spins = 0;
    int k;
    for (k = 0; k < 2; k++)
        while (DW2_REG32(chans[k] + CHCR) & 0x100u) {
            if (++spins < SPINS) {
                __asm__ volatile("pause");
                continue;
            }
            if (dw2_now_us() > until) {
                static unsigned int told;
                if (told++ < 20)
                    dw2_log("dma: ", "a frame's transfer did not end within a second of its vertical blank");
                return;
            }
            nap_grown(&nap, spins - SPINS);
        }
}
