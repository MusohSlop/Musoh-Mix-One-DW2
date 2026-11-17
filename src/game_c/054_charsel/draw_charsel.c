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
    FontPacket title[2][9], subtitle[2][6], mode[2][10];
} FontBlocks;

extern sceVif1Packet gVif1Packet[2];
typedef struct { CselBuff state; int fog_phase[3]; } CharSelectWork;
extern CselBuff *csel_buff;
extern void kiri_move(SpritePacket *, int *, int, int);
extern void g_SelLR_move(SelGour *, int, int, int);
extern void g_draw_mode_moji_vifgt(void *, FontPacket *);
#define ACTIVE_FRAME (*(int *)0x70003ffc)

void draw_charsel(void)
{
    int i, qwc;
    sceVif1Packet *vif;

    kiri_move((SpritePacket *)(csel_buff->pkt[ACTIVE_FRAME] + 0x720),
              ((CharSelectWork *)csel_buff)->fog_phase, csel_buff->frame, 0);
    g_SelLR_move((SelGour *)(csel_buff->pkt[ACTIVE_FRAME] + 0xa30),
                 csel_buff->timer, 10, csel_buff->direction);
    vif = &gVif1Packet[ACTIVE_FRAME];

    sceVif1PkRef(vif, (u_long128 *)&((FontBlocks *)csel_buff)->environment[ACTIVE_FRAME], 9, 0, 0, 0);
    qwc = 9;
    for (i = 0; i < 9; ++i)
        sceVif1PkRef(vif, (u_long128 *)&((FontBlocks *)csel_buff)->title[ACTIVE_FRAME][i], qwc, 0, 0, 0);
    for (i = 0; i < 6; ++i)
        sceVif1PkRef(vif, (u_long128 *)&((FontBlocks *)csel_buff)->subtitle[ACTIVE_FRAME][i], qwc, 0, 0, 0);
    g_draw_mode_moji_vifgt(vif, ((FontBlocks *)csel_buff)->mode[ACTIVE_FRAME]);
    sceVif1PkRef(vif, (u_long128 *)csel_buff->pkt[ACTIVE_FRAME], 214, 0, 0, 0);
    ++csel_buff->frame;
}
