#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
struct Def469 {unsigned char p0[6],linked,p7;unsigned short hp;unsigned char leader,p11[4],parent,rank,p17,character,behavior,p20[6];unsigned short value;unsigned char p28[4];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit469 {float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer;short hp,current,max;unsigned char team,moveMask,wait,killer,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];DW2_REL32(struct Def469) definition;};
#else
struct Unit469 {float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer;short hp,current,max;unsigned char team,moveMask,wait,killer,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];struct Def469*definition;};
#endif
struct Cell469 {unsigned char departures[2],arrivals[2],pad[4],groups[2],units[2];int mask;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Soldier478 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[10];signed char x,z;unsigned char pad12[16],active,visible,pad30[82]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_pad30_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad30_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_pad30_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad30_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad30_1a0[92]; void *dw2_p1fc; unsigned char dw2_pad30_200[28]; void *dw2_p21c; unsigned char dw2_pad30_220[48];};
#else
struct Soldier478 {unsigned char pad[10];signed char x,z;unsigned char pad12[16],active,visible,pad30[562];};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Battle478 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));struct Soldier478 units[9];unsigned char pad[12]; void *dw2_p14dc;};
#else
struct Battle478 {struct Soldier478 units[9];unsigned char pad[16];};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
#include "field_slots.h"
struct Main478 {unsigned char pad[0x3e30];int dw2_player_off;};   /* the player's unit: DW2_MAIN_UNIT */
extern struct Battle478*unit_group;extern struct Main478 maindata;
extern int abs(int);
#define D479_PLAYER DW2_MAIN_UNIT(struct Soldier478,maindata.dw2_player_off)
static __inline__ int Near478(struct Soldier478*p){int result=0;if(p->visible){if(p->active)result=1;else{int dx=abs(D479_PLAYER->x-p->x);int dz=abs(D479_PLAYER->z-p->z);if(dx<=5&&dz<=5)result=1;}}return result;}
int dw2_ps2_player_around(struct Unit469*p){int result=0;if(DW2_REL(p->definition)->character){if(p->mode<145){struct Soldier478*s=unit_group[DW2_SLOT(p->mode)].units;int i;for(i=0;i<9;i++,s++){if(Near478(s)){result=1;break;}}}else{unsigned char cell[2];cell[0]=(int)p->pos[0]/1000;cell[1]=(int)p->pos[1]/1000;{int dx=abs(D479_PLAYER->x-cell[0]);int dz=abs(D479_PLAYER->z-cell[1]);if(dx<=5&&dz<=5)result=1;}}}return result;}
/* EVERY UNIT DRAWN (include/field_slots.h): every group out on the map is near the player, so it comes onto the
   field and stays there; the PS2's test above is still what the stage's events go by */
int check_player_around(struct Unit469*p){if(DW2_FIELD_WIDE)return DW2_REL(p->definition)->character!=0;return dw2_ps2_player_around(p);}
int dw2_ps2_near(void*g){return dw2_ps2_player_around((struct Unit469*)g);}
#else
struct Main478 {unsigned char pad[0x3e30];struct Soldier478*player;};
extern struct Battle478*unit_group;extern struct Main478 maindata;
extern int abs(int);
static __inline__ int Near478(struct Soldier478*p){int result=0;if(p->visible){if(p->active)result=1;else{int dx=abs(maindata.player->x-p->x);int dz=abs(maindata.player->z-p->z);if(dx<=5&&dz<=5)result=1;}}return result;}
int check_player_around(struct Unit469*p){int result=0;if(p->definition->character){if(p->mode<145){struct Soldier478*s=unit_group[p->mode].units;int i;for(i=0;i<9;i++,s++){if(Near478(s)){result=1;break;}}}else{unsigned char cell[2];cell[0]=(int)p->pos[0]/1000;cell[1]=(int)p->pos[1]/1000;{int dx=abs(maindata.player->x-cell[0]);int dz=abs(maindata.player->z-cell[1]);if(dx<=5&&dz<=5)result=1;}}}return result;}
#endif
