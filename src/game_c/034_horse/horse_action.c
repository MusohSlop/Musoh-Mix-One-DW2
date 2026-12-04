#include "region.h"
/* HORSE_MAX as in include/034_horse.h (that header's HorseInfo clashes with this unit's own). */
#if DW2_REGION >= DW2_REGION_US
#define HORSE_MAX 48
#else
#define HORSE_MAX 64
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Horse{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[32]; void *dw2_p20[2]; void *dw2_p28[2]; void *dw2_p30[2]; void *dw2_p38; unsigned char dw2_pad_3c[132]; void *dw2_pc0[3]; unsigned char dw2_dw2_pad_38_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad_38_d0[128];float pos[4];unsigned char pad2[0x30];unsigned char displayed;unsigned char pad3[0x1b]; void *dw2_p1ac; unsigned char dw2_pad3_1b0[0x1c]; void *dw2_p1cc; unsigned char dw2_pad3_1d0[0x20];unsigned char*rider;int active,timer;short field1,field2;}Horse;
#else
typedef struct Horse{unsigned char pad[0x150];float pos[4];unsigned char pad2[0x30];unsigned char displayed;unsigned char pad3[0x5f];unsigned char*rider;int active,timer;short field1,field2;}Horse;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Player{unsigned char pad[32]; void *dw2_p20;Horse*unit;}Player;
#else
typedef struct Player{unsigned char pad[0x24];Horse*unit;}Player;
#endif
extern Player gPlayerData;extern Horse*gHorseInfoTop;extern unsigned int gGameMode;
extern void renew_frame_horse(Horse*),SetDispHorse(Horse*),GetOffHorse(void*);extern int bInViewVolumeHorse(float*);
static __inline__ void release(Horse*h){if(h){if(h->rider)GetOffHorse(h->rider+0x50);h->active=0;}}
void horse_action(void){Horse*h=gHorseInfoTop;int i;for(i=HORSE_MAX-1;i>=0;i--,h++){if(h->active){renew_frame_horse(h);if(!h->rider){float dx=h->pos[0]-gPlayerData.unit->pos[0],dz=h->pos[2]-gPlayerData.unit->pos[2];h->timer++;if((!(gGameMode&6)||(gGameMode&16))&&dx*dx+dz*dz>25000000.0f){release(h);continue;}}if(!h->displayed&&bInViewVolumeHorse(h->pos))SetDispHorse(h);}}}
