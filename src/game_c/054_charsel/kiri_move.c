#include "platform.h"
#include "region.h"
typedef unsigned long long u64;
typedef struct {u64 data[8];} Sprite124;
extern short ss_init_fogdata0[4][4],ss_init_fogdata1[12][4];
extern volatile int gResV_div;
extern void g_ivector_SetInitData(int*,const short*,int),g_ivector_ADD_gScreen(int*),g_ivector_SLL_4(int*),g_set_SprtXYZ(Sprite124*,int*,int),g_set_SprtUV(Sprite124*,int*);
#define SCE_GS_SET_RGBAQ(r,g,b,a,q) ((u64)(r)|((u64)(g)<<8)|((u64)(b)<<16)|((u64)(a)<<24)|((u64)(q)<<32))
static __inline__ u64 FogColor(int alpha){return SCE_GS_SET_RGBAQ(0x70,0x70,0x70,alpha,1);}
static __inline__ int FogAlpha(int phase){int value=phase&127;if(value<64)return value+1;return 128-value;}
#if DW2_REGION >= DW2_REGION_EU
/* Europe: the vertical fog offset is not computed. */
static __inline__ void FogOffset(int timer,int *x,int *y){int pos=timer/3;*x=pos%640;}
#else
static __inline__ void FogOffset(int timer,int *x,int *y){int pos=timer/3;*x=pos%640;*y=pos%448;}
#endif
void kiri_move(Sprite124 *packet,int *phase,int timer,int depth)
{
 int vector[4],offset,vertical,i,j;FogOffset(timer,&offset,&vertical);
 for(i=0;i<3;i++){
  int value,frame;
  if(!(timer&3))phase[i]++;
  {int tick=phase[i];frame=(tick>>7)&3;value=FogAlpha(tick);}
  for(j=0;j<4;j++,packet++){
#if DW2_PLATFORM == DW2_PLATFORM_PC
   /* (PC) The mist is two tiles side by side, 640 each, moving right by up to 640: enough for the game's 640 and
      not for a wide picture, where a black gap opened at one side and closed again as they moved. The layer's
      other two tiles are a row above the screen that never shows (the mist does not move up or down): here they
      are one more tile at each end of the row. */
   {int d=j>=2?(j==2?640:-640):0;g_ivector_SetInitData(vector,ss_init_fogdata0[j&1],gResV_div);vector[0]+=offset+d;vector[2]+=offset+d;}g_ivector_ADD_gScreen(vector);
#else
   g_ivector_SetInitData(vector,ss_init_fogdata0[j],gResV_div);vector[0]+=offset;vector[2]+=offset;g_ivector_ADD_gScreen(vector);
#endif
   g_ivector_SLL_4(vector);g_set_SprtXYZ(packet,vector,depth);
   g_ivector_SetInitData(vector,ss_init_fogdata1[i+frame*3],1);g_ivector_SLL_4(vector);g_set_SprtUV(packet,vector);packet->data[2]=FogColor(value);
  }
 }
}
