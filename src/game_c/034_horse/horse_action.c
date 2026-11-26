#include "region.h"
/* HORSE_MAX as in include/034_horse.h (that header's HorseInfo clashes with this unit's own). */
#if DW2_REGION >= DW2_REGION_US
#define HORSE_MAX 48
#else
#define HORSE_MAX 64
#endif
typedef struct Horse{unsigned char pad[0x150];float pos[4];unsigned char pad2[0x30];unsigned char displayed;unsigned char pad3[0x5f];unsigned char*rider;int active,timer;short field1,field2;}Horse;
typedef struct Player{unsigned char pad[0x24];Horse*unit;}Player;
extern Player gPlayerData;extern Horse*gHorseInfoTop;extern unsigned int gGameMode;
extern void renew_frame_horse(Horse*),SetDispHorse(Horse*),GetOffHorse(void*);extern int bInViewVolumeHorse(float*);
static __inline__ void release(Horse*h){if(h){if(h->rider)GetOffHorse(h->rider+0x50);h->active=0;}}
void horse_action(void){Horse*h=gHorseInfoTop;int i;for(i=HORSE_MAX-1;i>=0;i--,h++){if(h->active){renew_frame_horse(h);if(!h->rider){float dx=h->pos[0]-gPlayerData.unit->pos[0],dz=h->pos[2]-gPlayerData.unit->pos[2];h->timer++;if((!(gGameMode&6)||(gGameMode&16))&&dx*dx+dz*dz>25000000.0f){release(h);continue;}}if(!h->displayed&&bInViewVolumeHorse(h->pos))SetDispHorse(h);}}}
