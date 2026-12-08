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
typedef struct UnitBlock{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));UnitStats unit;unsigned char tail[36]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_tail_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_tail_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_1a0[92]; void *dw2_p1fc; unsigned char dw2_tail_200[28]; void *dw2_p21c; unsigned char dw2_tail_220[160]; void *dw2_p2c0; void *dw2_p2c4; void *dw2_p2c8; void *dw2_p2cc; void *dw2_p2d0; void *dw2_p2d4; void *dw2_p2d8; unsigned char dw2_tail_2dc[4]; char dw2_a2e0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_2e0[128]; void *dw2_p360[3]; unsigned char dw2_dw2_tail_2e0_36c[4]; char dw2_a370[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_2e0_370[128]; char dw2_a3f0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_3f0[92]; void *dw2_p44c; unsigned char dw2_tail_450[28]; void *dw2_p46c; unsigned char dw2_tail_470[160]; void *dw2_p510; void *dw2_p514; void *dw2_p518; void *dw2_p51c; void *dw2_p520; void *dw2_p524; void *dw2_p528; unsigned char dw2_tail_52c[4]; char dw2_a530[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_530[128]; void *dw2_p5b0[3]; unsigned char dw2_dw2_tail_530_5bc[4]; char dw2_a5c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_530_5c0[128]; char dw2_a640[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_640[92]; void *dw2_p69c; unsigned char dw2_tail_6a0[28]; void *dw2_p6bc; unsigned char dw2_tail_6c0[160]; void *dw2_p760; void *dw2_p764; void *dw2_p768; void *dw2_p76c; void *dw2_p770; void *dw2_p774; void *dw2_p778; unsigned char dw2_tail_77c[4]; char dw2_a780[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_780[128]; void *dw2_p800[3]; unsigned char dw2_dw2_tail_780_80c[4]; char dw2_a810[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_780_810[128]; char dw2_a890[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_890[92]; void *dw2_p8ec; unsigned char dw2_tail_8f0[28]; void *dw2_p90c; unsigned char dw2_tail_910[160]; void *dw2_p9b0; void *dw2_p9b4; void *dw2_p9b8; void *dw2_p9bc; void *dw2_p9c0; void *dw2_p9c4; void *dw2_p9c8; unsigned char dw2_tail_9cc[4]; char dw2_a9d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_9d0[128]; void *dw2_pa50[3]; unsigned char dw2_dw2_tail_9d0_a5c[4]; char dw2_aa60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_9d0_a60[128]; char dw2_aae0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_ae0[92]; void *dw2_pb3c; unsigned char dw2_tail_b40[28]; void *dw2_pb5c; unsigned char dw2_tail_b60[160]; void *dw2_pc00; void *dw2_pc04; void *dw2_pc08; void *dw2_pc0c; void *dw2_pc10; void *dw2_pc14; void *dw2_pc18; unsigned char dw2_tail_c1c[4]; char dw2_ac20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_c20[128]; void *dw2_pca0[3]; unsigned char dw2_dw2_tail_c20_cac[4]; char dw2_acb0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_c20_cb0[128]; char dw2_ad30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_d30[92]; void *dw2_pd8c; unsigned char dw2_tail_d90[28]; void *dw2_pdac; unsigned char dw2_tail_db0[160]; void *dw2_pe50; void *dw2_pe54; void *dw2_pe58; void *dw2_pe5c; void *dw2_pe60; void *dw2_pe64; void *dw2_pe68; unsigned char dw2_tail_e6c[4]; char dw2_ae70[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_e70[128]; void *dw2_pef0[3]; unsigned char dw2_dw2_tail_e70_efc[4]; char dw2_af00[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_e70_f00[128]; char dw2_af80[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_f80[92]; void *dw2_pfdc; unsigned char dw2_tail_fe0[28]; void *dw2_pffc; unsigned char dw2_tail_1000[160]; void *dw2_p10a0; void *dw2_p10a4; void *dw2_p10a8; void *dw2_p10ac; void *dw2_p10b0; void *dw2_p10b4; void *dw2_p10b8; unsigned char dw2_tail_10bc[4]; char dw2_a10c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_10c0[128]; void *dw2_p1140[3]; unsigned char dw2_dw2_tail_10c0_114c[4]; char dw2_a1150[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_10c0_1150[128]; char dw2_a11d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_11d0[92]; void *dw2_p122c; unsigned char dw2_tail_1230[28]; void *dw2_p124c; unsigned char dw2_tail_1250[160]; void *dw2_p12f0; void *dw2_p12f4; void *dw2_p12f8; void *dw2_p12fc; void *dw2_p1300; void *dw2_p1304; void *dw2_p1308; unsigned char dw2_tail_130c[4]; char dw2_a1310[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_1310[128]; void *dw2_p1390[3]; unsigned char dw2_dw2_tail_1310_139c[4]; char dw2_a13a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_1310_13a0[128]; char dw2_a1420[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_1420[92]; void *dw2_p147c; unsigned char dw2_tail_1480[28]; void *dw2_p149c; unsigned char dw2_tail_14a0[60]; void *dw2_p14dc;}UnitBlock;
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
