#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#include "field_slots.h"   /* EVERY UNIT DRAWN: every group on the field */
#endif
#include "region.h"
#if DW2_PAL
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
typedef struct LeaderStats{unsigned char prefix[14],members;}LeaderStats;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{unsigned char prefix[38],members;unsigned char pad[23];short rating;int score;unsigned pad2[2];DW2_REL32(LeaderStats) leader;}Group;
#else
typedef struct Group{unsigned char prefix[38],members;unsigned char pad[23];short rating;int score;unsigned pad2[2];LeaderStats*leader;}Group;
#endif
typedef struct UnitStats{unsigned char prefix[72];int points;}UnitStats;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_field_layout.h"
typedef struct UnitBlock {
    UnitStats unit;                 /* leader's points at +0x48 */
    unsigned char pad4c[0x70 - 0x4c];
    Dw2FieldMemberBody body;
    Dw2FieldGroupRest rest;
} UnitBlock;
DW2_FIELD_GROUP_VIEW(UnitBlock);
DW2_FIELD_CHECK(LeaderPoints, DW2_FIELD_OFFSET(UnitBlock, unit.points, 0x48, 0x48));
#else
typedef struct UnitBlock{UnitStats unit;unsigned char tail[0x14e0-76];}UnitBlock;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct MainData{
 unsigned char prefix[0x3dcc];int defeats;unsigned char pad[16];int total;unsigned char pad2[8];
 int defeatBonus,otherBonus,timeBonus,serviceBonus;unsigned char pad3[52];int dw2_player_off;   /* the player's unit: DW2_MAIN_UNIT */
 unsigned char pad4[4],player;unsigned char pad5[43];int time;
}MainData;
#else
typedef struct MainData{
 unsigned char prefix[0x3dcc];int defeats;unsigned char pad[16];int total;unsigned char pad2[8];
 int defeatBonus,otherBonus,timeBonus,serviceBonus;unsigned char pad3[52];UnitStats*selected;
 unsigned char pad4[4],player;unsigned char pad5[43];int time;
}MainData;
#endif
extern MainData maindata;extern Group group_info[2][255];extern UnitBlock*unit_group;
extern void env_sound_set(int),free(void*);
static inline int Clamp(int maximum,int value){int result=maximum;if(value<=maximum)result=value;return result;}
void end_comalgo(void){
 int bonus,side,index,total,service;Group*g;UnitBlock*units;
 env_sound_set(0);
 if(maindata.time<=FR(36000))bonus=2000;else{bonus=2000-((maindata.time/FR(60)-600)/60)*40;if(bonus<0)bonus=0;}
 units=unit_group;g=group_info[0];
 for(side=0;side<2;side++)for(index=0;index<255;index++,g++){
  if(side==0&&maindata.player==index)continue;
  g->score+=g->rating*g->rating/200+bonus;
 }
 {Group *player=&group_info[0][maindata.player];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(DW2_REL(player->leader)->members==player->members){
#else
 if(player->leader->members==player->members){
#endif
  int points=(units + 144)->unit.points+2000;
  if(points>=10000)(units + 144)->unit.points=9999;else (units + 144)->unit.points=points;
  (group_info[0] + maindata.player)->score=(units + 144)->unit.points;
 }
 }
 {int defeats=maindata.defeats*maindata.defeats/200;
 maindata.defeatBonus=defeats<10000?defeats:9999;}
 if(maindata.time<=FR(36000))maindata.timeBonus=2000;
 else maindata.timeBonus=2000-((maindata.time/FR(60)-600)/60)*40;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 service=DW2_MAIN_UNIT(UnitStats,maindata.dw2_player_off)->points;
#else
 service=maindata.selected->points;
#endif
 total=maindata.defeatBonus+service;
 {int other=maindata.timeBonus+maindata.otherBonus;total+=other;}
 maindata.serviceBonus=service;
 {int points=Clamp(99999,total);
 maindata.total=points;(group_info[0] + maindata.player)->score=points;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 dw2_field_close(unit_group);
#else
 free(unit_group);
#endif
}
