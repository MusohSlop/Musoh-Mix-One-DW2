#include "frame_parity.h"
typedef unsigned char u8;
typedef struct {int active;u8 rest[36];} StillAnime;
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: on x86-64 the animations at 0xb88 (JP 0xb98) and the line at 0x247c, as EnidingInit's and StillControl's
   views have them there */
#if DW2_REGION >= DW2_REGION_US
typedef struct {u8 header[2][160];u8 packets[2][8][144];u8 pad[__SIZEOF_POINTER__ == 8 ? 328 : 296];StillAnime animation[8];u8 gap[__SIZEOF_POINTER__ == 8 ? 6068 : 6060];int line;} Ending;
#else
typedef struct {u8 header[2][160];u8 packets[2][8][144];u8 pad[__SIZEOF_POINTER__ == 8 ? 344 : 304];StillAnime animation[8];} Ending;
#endif
#else
#if DW2_REGION >= DW2_REGION_US
/* US: animation at 0xb68; the current text line sits after the 0x17a8-byte message buffer (0x2454). */
typedef struct {u8 header[2][160];u8 packets[2][8][144];u8 pad[296];StillAnime animation[8];u8 gap[6060];int line;} Ending;
#else
typedef struct {u8 header[2][160];u8 packets[2][8][144];u8 pad[304];StillAnime animation[8];} Ending;
#endif
#endif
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
    if(tick<DW2_FRAMES(260) || tick>=DW2_FRAMES(2100))return;
    tick-=DW2_FRAMES(260);
#if DW2_REGION >= DW2_REGION_US
    /* US: the line counter is set here (one line per 40 frames, at most 50) instead of in EcArgControl. */
    {
        int line=(int)tick/40;
        if(line<50)ecp->line=line;
        else ecp->line=50;
    }
#else
    EcArgControl(tick);
#endif
    MojiControl(tick);StillControl(frame,tick);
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
