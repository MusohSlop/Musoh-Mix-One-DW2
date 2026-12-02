#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
extern char gVif1Packet[64],gInitVU1Packet[64],GsWSMATRIX[64],NLMATRIX[64],NCMATRIX[64];
extern int gGameMode;
extern float PROJECTION;
extern void sceVif1PkRef(void*,void*,int,int,int,int),sceVif1PkCnt(void*,int),sceVif1PkAlign(void*,int,int),sceVif1PkOpenUpkCode(void*,int,int,int,int),sceVif1PkAddUpkData32N(void*,void*,int),sceVif1PkCloseUpkCode(void*),sceVif1PkAddCode(void*,int);
extern void*sceVif1PkTerminate(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the camera, the light matrices and INITIALIZE's entry handed to the natives, which make the VIF's upload of
   them only when the models are not drawn natively (port/src/native_stage.c, dw2_native_initdraw) */
extern int dw2_native_initdraw(void*,int,const void*,const void*,const void*);
void InitDrawVU1(void){void*p=gVif1Packet+DW2_FRAME_PARITY*32;int e;d2s_ref_env(p,gInitVU1Packet,2);if((gGameMode&18)==2||(gGameMode&224))e=0x0c;else if(PROJECTION<600.0f)e=0x0e;else e=0x10;dw2_native_initdraw(p,e,GsWSMATRIX,NLMATRIX,NCMATRIX);}
#else
void InitDrawVU1(void){void*p=gVif1Packet+DW2_FRAME_PARITY*32;sceVif1PkRef(p,gInitVU1Packet,4,0,0,0);sceVif1PkCnt(p,0);sceVif1PkAlign(p,2,0);sceVif1PkOpenUpkCode(p,0,108,4,4);sceVif1PkAddUpkData32N(p,GsWSMATRIX,16);sceVif1PkAddUpkData32N(p,NLMATRIX,16);sceVif1PkAddUpkData32N(p,NCMATRIX,16);sceVif1PkCloseUpkCode(p);if((gGameMode&18)==2||(gGameMode&224))sceVif1PkAddCode(p,0x1500000c);else if(PROJECTION<600.0f)sceVif1PkAddCode(p,0x1500000e);else sceVif1PkAddCode(p,0x15000010);sceVif1PkAddCode(p,0x03000180);sceVif1PkAddCode(p,0x020000c7);sceVif1PkTerminate(p);}
#endif
