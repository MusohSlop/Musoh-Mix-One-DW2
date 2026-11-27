#define OC_REGION_ONLY
#include "047_option.h"
extern unsigned char *ocp;
extern int g_bSoftReset;
extern unsigned char gVif1Packet[2][32];
extern int wait_vsync(void),OptionEditInput(int),OptionOpEdInput(int);
extern void OptionEditInit(void),OptionEditEnd(int),Ls5MakeRGB(int,int,int),KPutsPlRGBSet(int,int,int,int),OptionEditMessagePut(int),OptionEditSubWindow(void),OptionEditAnime(int),OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),OModelPut(void),KPutsVifTrans(void),kSndWrapFlush(int),OptionOpEdInit(int),OptionOpEdEnd(int),OptionAdviceOnOff(int,int,int),OptionOpEdCommonPut(int),fade_start(int,int,int),fade_proc(void*,int);
static __inline__ int abort86(void){if(g_bSoftReset)*(int*)(ocp+OC_OFS(0x38ee8 + OC_GROW))=1;else if(!*(int*)(ocp+OC_OFS(0x38ee8 + OC_GROW)))goto z;return 1;z:return 0;}
void OptionEditPlayStart(int frame){unsigned i=0;int started=0;fade_start(OC_FR(16),0,1);while(i<OC_FR(17)){if(started){frame=wait_vsync();if(abort86())break;}else started=1;OptionOpEdCommonPut(frame);i++;OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);(*(int*)(ocp+OC_OFS(0x38d74)))++;OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);fade_proc(gVif1Packet[frame],frame);}frame=wait_vsync();fade_proc(gVif1Packet[frame],frame);wait_vsync();wait_vsync();}
