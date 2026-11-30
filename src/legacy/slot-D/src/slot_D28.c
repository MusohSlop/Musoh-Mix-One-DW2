#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
typedef unsigned long long u64;
extern u64 pad_tr;
extern void check_pad_data(void),kSndWrapFlush(int),msSeOnMenu(int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: SKIP WITH X (0x2baadc) */
int movie_skip_key(void){int result;check_pad_data();result=0;if(pad_tr&MOD_PICK(SKIP_WITH_X,8,0x4008)){msSeOnMenu(4,112);kSndWrapFlush(1);result=1;}return result;}
#else
int movie_skip_key(void){int result;check_pad_data();result=0;if(pad_tr&8){msSeOnMenu(4,112);kSndWrapFlush(1);result=1;}return result;}
#endif
extern int gScreenX,gScreenY;
void g_ivector_ADD_gScreen(int *v){int a=v[0],b=v[1],c=v[2],d=v[3];v[0]=a+gScreenX;v[1]=b+gScreenY;v[2]=c+gScreenX;v[3]=d+gScreenY;}
