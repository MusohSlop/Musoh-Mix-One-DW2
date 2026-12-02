#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#include "dw2_setprim_rec.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned char u8;
typedef struct {int active;u8 rest[36];} StillAnime;
typedef struct {u8 header[2][160];u8 packets[2][8][144];u8 pad[304];StillAnime animation[8];} Ending;
typedef struct {u8 data[32];} VifPacket;
extern Ending *ecp;
extern VifPacket gVif1Packet[2];
extern void EcArgControl(unsigned int);
extern void MojiControl(unsigned int);
extern void StillControl(int,unsigned int);
extern void still_anime(int,unsigned int,unsigned int);
extern void sceVif1PkRef(void *,void *,int,int,int,int);
extern void KPutsVifTrans(void);
void ending_funccall(int frame,unsigned int tick) {
    unsigned int i;
    int buffer,j;
    VifPacket *vif;
    if(tick<260 || tick>=2100)return;
    tick-=260;
    EcArgControl(tick);MojiControl(tick);StillControl(frame,tick);
    for(i=0;i<8;++i)still_anime(frame,tick,i);
    buffer=DW2_FRAME_PARITY;
    vif=&gVif1Packet[buffer];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2s_ref_env(vif, ecp->header[buffer], 8);
    for(j=0;j<8;++j) {
        u8 *packet=ecp->packets[buffer][j];
        if(ecp->animation[j].active)d2s_ref_glyph(vif, packet);
#else
    sceVif1PkRef(vif,ecp->header[buffer],10,0,0,0);
    for(j=0;j<8;++j) {
        u8 *packet=ecp->packets[buffer][j];
        if(ecp->animation[j].active)sceVif1PkRef(vif,packet,9,0,0,0);
#endif
    }
    KPutsVifTrans();
}
