#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define EVE_WINDOW_X 16
#if DW2_REGION >= DW2_REGION_FR
#define EVE_WINDOW_Y 432
#elif DW2_REGION >= DW2_REGION_EU
#define EVE_WINDOW_Y 416
#else
#define EVE_WINDOW_Y 352
#endif
#define EVE_WINDOW_CENTER 1
#define EVE_WINDOW_W 608
#if DW2_REGION >= DW2_REGION_FR
#define EVE_WINDOW_H 96
#else
#define EVE_WINDOW_H 112
#endif
#else
#define EVE_WINDOW_X 0
#define EVE_WINDOW_Y 388
#define EVE_WINDOW_CENTER 0
#define EVE_WINDOW_W 640
#define EVE_WINDOW_H 44
#endif
typedef struct {int active;char pad[72];} Effect76;
typedef struct {int active;char pad[16];} Effect20;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): _sMotEveData (059_evefunc.h's MotEveData): the ship objects at 0x3a0, the catapults' objects, the
   event files' and work pointers named (0x9f0 bytes on x86-64) */
typedef struct {int active;char pad[8];void *dw2_p0c[2];char dw2_pad14[4];void *dw2_p18;char dw2_pad1c[4];void *dw2_p20;char dw2_pad24[0x28];} dw2_Effect76;
typedef struct {
 char prefix[336];float colors[3][4],direction[4],ambient[4],fade;int counter;
 char pad0[24],splash[320];int array0[20],array1[20];void *array2[20];
 dw2_Effect76 effects[7];Effect20 small_effects[8];
 int value1700,pad1[2],value1712,pad2[0]; void *dw2_p6b4; int dw2_pad2_6b8[1],value1724;
 char pad3[44];int enabled,counter1776,cinema;
 char pad4[0]; void *dw2_p6f8[54]; void *dw2_p7d0; char dw2_pad4_7d4[8];int messages[2],stack_depth,value2024,pad5;unsigned char branches[8];
} EventState;
#else
typedef struct {
 char prefix[336];float colors[3][4],direction[4],ambient[4],fade;int counter;
 char pad0[24],splash[320];int array0[20],array1[20],array2[20];
 Effect76 effects[7];Effect20 small_effects[8];
 int value1700,pad1[2],value1712,pad2[2],value1724;
 char pad3[44];int enabled,counter1776,cinema;
 char pad4[228];int messages[2],stack_depth,value2024,pad5;unsigned char branches[8];
} EventState;
#endif
typedef struct {int id;char pad[8];} RunArc;
extern EventState _sMotEveData;
extern RunArc _sRunArc[20];
extern int g_bEventNow;
extern void g_EventSetEndFlag(int),g_EventSetFinishFlag(int),KPutsStandard(void),KWindowPos(int,int),KPutsSeatFade(int,int,int),KWindowSetCentering(int),KWindowSize(int,int),g_EventStartCinemaScope(int,int),init_splash_ship_table(void*),init_sight_stage_range(void),get_light_color(int,float*),get_light_vector(int,float*),GetAmbient(float*),incdec_light_cof(int,float*),g_EventSetCancelFlag(int);
void g_InitEventData(void) {
 int i,invalid_id;unsigned char *branch;float light[4];
 g_EventSetEndFlag(0);g_EventSetFinishFlag(0);KPutsStandard();KWindowPos(EVE_WINDOW_X,EVE_WINDOW_Y);
 for(i=1;i>=0;i--)_sMotEveData.messages[i]=0;
 KPutsSeatFade(0,1,0);KWindowSetCentering(EVE_WINDOW_CENTER);KWindowSize(EVE_WINDOW_W,EVE_WINDOW_H);
 if(!_sMotEveData.cinema)g_EventStartCinemaScope(32,1);
 invalid_id=-1;
 for(i=19;i>=0;i--)_sRunArc[i].id=invalid_id;
 _sMotEveData.enabled=1;_sMotEveData.counter1776=0;
 for(i=0;i<20;i++){_sMotEveData.array0[i]=0;_sMotEveData.array1[i]=0;_sMotEveData.array2[i]=0;}
 init_splash_ship_table(_sMotEveData.splash);init_sight_stage_range();
 _sMotEveData.counter=0;g_bEventNow=1;
 get_light_color(0,_sMotEveData.colors[0]);get_light_color(1,_sMotEveData.colors[1]);get_light_color(2,_sMotEveData.colors[2]);
 get_light_vector(2,_sMotEveData.direction);GetAmbient(_sMotEveData.ambient);
 _sMotEveData.fade=0;
 for(i=7;i>=0;i--)_sMotEveData.small_effects[i].active=0;
 _sMotEveData.value1712=127;_sMotEveData.value1700=0;
 for(i=6;i>=0;i--)_sMotEveData.effects[i].active=0;
 _sMotEveData.stack_depth=0;
 branch=&_sMotEveData.branches[7];
 for(i=7;i>=0;i--)*branch--=0;
 light[0]=0;light[1]=0;light[2]=0;light[3]=1;
 incdec_light_cof(15,light);
 _sMotEveData.value2024=_sMotEveData.value1724=0;g_EventSetCancelFlag(0);
}
