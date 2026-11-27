#define OC_REGION_ONLY
#include "047_option.h"
extern unsigned char *ocp;
extern int g_bSoftReset;
extern unsigned char gVif1Packet[2][32];
extern int wait_vsync(void),OptionEditInput(int),OptionOpEdInput(int);
extern void OptionEditInit(void),OptionEditEnd(int),Ls5MakeRGB(int,int,int),KPutsPlRGBSet(int,int,int,int),OptionEditMessagePut(int),OptionEditSubWindow(void),OptionEditAnime(int),OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),OModelPut(void),KPutsVifTrans(void),kSndWrapFlush(int),OptionOpEdInit(int),OptionOpEdEnd(int),OptionAdviceOnOff(int,int,int),OptionOpEdCommonPut(int),fade_start(int,int,int),fade_proc(void*,int);
struct Edit86{unsigned int key;int selected,font;};
struct Opt86{char pad[OC_OFS(0x38e24 + OC_GROW)];struct Edit86 edit[8];};
static __inline__ int abort86(void){if(g_bSoftReset)*(int*)(ocp+OC_OFS(0x38ee8 + OC_GROW))=1;else if(!*(int*)(ocp+OC_OFS(0x38ee8 + OC_GROW)))goto z;return 1;z:return 0;}
void OptionEditLoop(void){int finished=0,frame,i;OptionEditInit();while(!finished){frame=wait_vsync();if(abort86())break;finished=OptionEditInput(frame);for(i=0;i<8;i++){Ls5MakeRGB(frame,i+16,14);KPutsPlRGBSet(((struct Opt86*)ocp)->edit[i].font,128,128,128);}OptionEditMessagePut(frame);OptionEditSubWindow();OptionEditAnime(frame);OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);(*(int*)(ocp+OC_OFS(0x38d74)))++;OptionVifTrans(frame);OModelPut();KPutsVifTrans();kSndWrapFlush(1);}OptionEditEnd(wait_vsync());}
