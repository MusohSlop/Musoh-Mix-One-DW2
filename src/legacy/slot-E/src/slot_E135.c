#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned char u8;
typedef struct {u8 data[32];} VifPacket;
typedef struct {u8 prefix[5440];u8 fonts_a[2][5][144];u8 fonts_b[2][6][144];} FontBlocks;
extern VifPacket gVif1Packet[2];
extern u8 *ssel_buff;
extern void kiri_move(void *,void *,int,int),g_SelLR_move(void *,int,int,int);
extern void sceVif1PkRef(void *,void *,int,int,int,int),g_draw_mode_moji_vifgt(void *,void *);
void draw_stagesel(void) {
    int i,qwc=9;
    VifPacket *vif;
    kiri_move((void *)(DW2_FRAME_PARITY*2576+(unsigned int)ssel_buff+1760),ssel_buff+11976,*(int *)(ssel_buff+11904),65524);
    g_SelLR_move((void *)(DW2_FRAME_PARITY*2576+(unsigned int)ssel_buff+2544),*(int *)(ssel_buff+11888),10,*(int *)(ssel_buff+11900));
    vif=&gVif1Packet[DW2_FRAME_PARITY];
    sceVif1PkRef(vif,ssel_buff+DW2_FRAME_PARITY*144,9,0,0,0);
    sceVif1PkRef(vif,ssel_buff+288+DW2_FRAME_PARITY*2576,161,0,0,0);
    for(i=0;i<5;++i)sceVif1PkRef(vif,((FontBlocks *)ssel_buff)->fonts_a[DW2_FRAME_PARITY][i],qwc,0,0,0);
    for(i=0;i<6;++i)sceVif1PkRef(vif,((FontBlocks *)ssel_buff)->fonts_b[DW2_FRAME_PARITY][i],qwc,0,0,0);
    g_draw_mode_moji_vifgt(vif,ssel_buff+8608+DW2_FRAME_PARITY*1440);
    ++*(int *)(ssel_buff+11904);
}
