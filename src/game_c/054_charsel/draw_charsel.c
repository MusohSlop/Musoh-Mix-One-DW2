#include "frame_parity.h"
#include "230_libvifpk.h"
#include "054_charsel.h"

typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct { u64 data[8]; } SpritePacket;
typedef struct SelGour {
    u64 tag;
    u64 rgbaq0, xyz0, rgbaq1, xyz1;
    u64 rgbaq2, xyz2, rgbaq3, xyz3;
    u64 pad;
} SelGour;
typedef struct { u8 bytes[144]; } FontPacket;
typedef struct {
    unsigned command, address, pad, vif;
    u64 tag[2], registers[14];
} MenuPacket;
typedef struct {
    u8 prefix[48];
    MenuPacket environment[2];
    FontPacket title[2][CSEL_TITLE_N], subtitle[2][CSEL_SUB_N], mode[2][CSEL_MODE_N];
} FontBlocks;

extern sceVif1Packet gVif1Packet[2];
typedef struct { CselBuff state; int fog_phase[3]; } CharSelectWork;
extern CselBuff *csel_buff;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void kiri_move(SpritePacket *, int *, int, int);   /* as defined */
#define kiri_move(s, f, t, d) (kiri_move)(s, (int *)(int)(f), t, d)
#else
extern void kiri_move(SpritePacket *, long, int, int); /* FAKEMATCH: fog pointer passed as a long, see draw_charsel */
#endif
extern void g_SelLR_move(SelGour *, int, int, int);
extern void g_draw_mode_moji_vifgt(void *, FontPacket *);
#define ACTIVE_FRAME (DW2_FRAME_PARITY)
#if DW2_REGION == DW2_REGION_FR
/* FAKEMATCH (France only, where fog_phase and frame sit above 0x7fff): the argument setup needs csel_buff in v1 and
   the a1 extension issued after a3 = 0. A do { } while (0) around everything up to the mode text (loop notes) gives
   the registers, and a frame = frame self-assignment (no code) before the call gives the order. */
#define DC_WRAP_BEGIN do {
#define DC_WRAP_END } while (0);
#define DC_FRAME_TOUCH() (csel_buff->frame = csel_buff->frame)
#else
#define DC_WRAP_BEGIN
#define DC_WRAP_END
#define DC_FRAME_TOUCH() ((void)0)
#endif

void draw_charsel(void)
{
    int i, qwc;
    sceVif1Packet *vif;

    DC_WRAP_BEGIN
    {
        SpritePacket *sprite = (SpritePacket *)(csel_buff->pkt[ACTIVE_FRAME] + 0x720);
        int fog = (int)((CharSelectWork *)csel_buff)->fog_phase;
        int never = fog != 0;
        /* FAKEMATCH: passing fog as a long leaves a same-register extendsidi2 on a1 (it emits no code)
           that fills the empty sched2 slot beside sd s2. never & 2 is always 0 (combine folds it by
           nonzero bits), but it keeps fog live past the extension until combine, so combine cannot
           fold the extension into the addiu. */
        DC_FRAME_TOUCH();
        kiri_move(sprite, (long)fog, csel_buff->frame, 0);
        g_SelLR_move((SelGour *)(csel_buff->pkt[ACTIVE_FRAME] + 0xa30),
                     csel_buff->timer, 10 + (never & 2), csel_buff->direction);
    }
    vif = &gVif1Packet[ACTIVE_FRAME];

    sceVif1PkRef(vif, (u_long128 *)&((FontBlocks *)csel_buff)->environment[ACTIVE_FRAME], 9, 0, 0, 0);
    qwc = 9;
    for (i = 0; i < CSEL_TITLE_N; ++i)
        sceVif1PkRef(vif, (u_long128 *)&((FontBlocks *)csel_buff)->title[ACTIVE_FRAME][i], qwc, 0, 0, 0);
    for (i = 0; i < CSEL_SUB_N; ++i)
        sceVif1PkRef(vif, (u_long128 *)&((FontBlocks *)csel_buff)->subtitle[ACTIVE_FRAME][i], qwc, 0, 0, 0);
    DC_WRAP_END
    g_draw_mode_moji_vifgt(vif, ((FontBlocks *)csel_buff)->mode[ACTIVE_FRAME]);
    sceVif1PkRef(vif, (u_long128 *)csel_buff->pkt[ACTIVE_FRAME], 214, 0, 0, 0);
    ++csel_buff->frame;
}
