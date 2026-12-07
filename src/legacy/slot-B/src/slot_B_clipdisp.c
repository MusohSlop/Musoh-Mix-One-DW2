typedef struct DispModel DispModel;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 021_frame.h Frame: display at 0x48, horse at 0x50, pivot at 0x180, active at 0x1c0 */
typedef struct UnitOwner{unsigned char p[0x20];void *dw2_p20[5];DispModel*owner;struct UnitOwner*attached;unsigned char p1[__SIZEOF_POINTER__ == 8 ? 0x128 : 0x114];float pos[4];unsigned char p2[0x30];unsigned char flag;}UnitOwner;
#else
typedef struct UnitOwner{unsigned char p[0x34];DispModel*owner;struct UnitOwner*attached;unsigned char p1[0x114];float pos[4];unsigned char p2[0x30];unsigned char flag;}UnitOwner;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Info{unsigned char p[0x17],flag,p1[__SIZEOF_POINTER__ == 8 ? 0x218 : 0x1d8];__INTPTR_TYPE__ blocked;}Info;   /* PC (64-bit): a horse's rider at 0x230 (034_horse.h) */
#else
typedef struct Info{unsigned char p[0x17],flag,p1[0x1d8];int blocked;}Info;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Coord{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[128]; void *dw2_p80[2];void*parent;}Coord;
#else
typedef struct Coord{unsigned char p[0x88];void*parent;}Coord;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct DispModel{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[8];Info*info;Coord*coord;unsigned char p1[0]; void *dw2_p10[2];UnitOwner*unit;unsigned char p2[0]; void *dw2_p1c; unsigned char dw2_p2_20[4];short field24;signed char flag;unsigned char p3[5];short counter,clip;char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float view[4];unsigned char p4[880]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p4_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_p4_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p4_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_p4_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p4_2130[24]; void *dw2_p2148; unsigned char dw2_p4_214c[28]; void *dw2_p2168; unsigned char dw2_p4_216c[28]; void *dw2_p2188; unsigned char dw2_p4_218c[28]; void *dw2_p21a8; unsigned char dw2_p4_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_p4_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_p4_21c4[28];};
#else
struct DispModel{unsigned char p[8];Info*info;Coord*coord;unsigned char p1[8];UnitOwner*unit;unsigned char p2[8];short field24;signed char flag;unsigned char p3[5];short counter,clip;float view[4];unsigned char p4[0x21a0];};
#endif
extern DispModel*gDData;extern unsigned int gGameMode;extern float PROJECTION,Fog_inf[6],GsVCMATRIX[4][4];extern void sceVu0ApplyMatrix(float*,float(*)[4],float*),revise_motion_pos(DispModel*);extern int fptosi(float),bInViewVolumeHorse(float*);
static __inline__ void clear_model(DispModel*p){if(p){if(p->counter>0)revise_motion_pos(p);p->coord->parent=0;p->flag=0;p->info=0;p->field24=0;p->counter=0;if(p->unit){p->unit->flag=0;p->unit->owner=0;p->unit=0;}}}
static __inline__ int check_view(float*input,float*p){float in[4],near,x,y;if((gGameMode&0x12)==2)near=96.0f;else near=196.0f;in[0]=input[0];in[1]=input[1];in[2]=input[2];in[3]=1.0f;sceVu0ApplyMatrix(p,GsVCMATRIX,in);y=p[3]+PROJECTION*0.6875f;x=p[3]+PROJECTION*0.4375f;if(p[2]>near&&p[2]<Fog_inf[3]&&p[0]<x&&p[0]>-x&&p[1]<y&&p[1]>-y)return(fptosi(p[2]-near)>>6)+1;return 0;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "disp_slots.h"     /* PC: DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN) */
#else
#define DISP_UNITS 28
#define DISP_SLOTS 56
#endif
void ClipDispUnit(void){int i;DispModel*p=gDData;for(i=0;i<DISP_SLOTS;i++,p++){if(!p->flag)continue;if((!(gGameMode&6)||(gGameMode&16))&&i<DISP_UNITS&&!p->info->flag)continue;if(i<DISP_UNITS){p->clip=check_view(p->unit->pos,p->view);if(p->clip)continue;if(p->unit->attached)clear_model(p->unit->attached->owner);}else{if(p->info->blocked)continue;p->clip=bInViewVolumeHorse(p->unit->pos);if(p->clip)continue;}clear_model(p);}}
