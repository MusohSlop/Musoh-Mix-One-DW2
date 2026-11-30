#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
#if DW2_PAL
#define FR(n) ((n) * 5 / 6) /* 60 Hz frame count at 50 Hz */
#else
#define FR(n) (n)
#endif
typedef struct ArmyMorale {unsigned char unknown[0x270];short morale;unsigned char tail[0x1e];} ArmyMorale;
typedef struct MainMorale {ArmyMorale armies[2][12];unsigned char pad[0xe4];int timer;} MainMorale;
extern MainMorale maindata;
extern void change_army_morale(int,int,int);
void morale_auto_inclease(int side){if(!(maindata.timer%FR(360))){int i;ArmyMorale*p=maindata.armies[side];for(i=0;i<12;i++,p++)if((p->morale+1)%100)change_army_morale(side,i,MOD_PICK(VERY_HARD,1,2));   /* VERY HARD (0x2591b0) */}}
