#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "042_maindata.h"
#include "region.h"
#if DW2_PAL /* 50 Hz frame counts */
#define ARMY_CALC_MIN 1500
#define ARMY_CALC_2MIN 3000
#define ARMY_CALC_2S 100
#else
#define ARMY_CALC_MIN 1800
#define ARMY_CALC_2MIN 3600
#define ARMY_CALC_2S 120
#endif
extern int check_dead_for_leader(GroupInfo *group);
typedef struct PlayerCell {
    unsigned char pad0[8];
    unsigned char cell_x, cell_z;
} PlayerCell;

static inline void clear_army_totals(Army *army)
{army->w27c=0;army->w25c=0;}
static inline void add_army_power(Army *army, int power)
{army->w27c+=power;}
static inline void add_army_member(Army *army)
{army->w25c++;}
static inline int pack_map_cell(unsigned char x, unsigned char z)
{
    return z | (x << 4);
}

static inline int leader_cell(int side_offset, int leader)
{
    int leader_offset = leader * (int)sizeof(GroupInfo);
    const GroupInfo *group = (const GroupInfo *)((const unsigned char *)&group_info
                                                + (leader_offset + side_offset));

    /* These fields are the map cell coordinates at 0x1e and 0x1f. */
    return pack_map_cell(group->rank, group->force);
}
void army_data_calc(void)
{
 int side,i,t,k,max,eng;
 unsigned short mor;
 Army *a,*e;
 GroupInfo *g;
 if(maindata.time%ARMY_CALC_MIN==0){
  t=maindata.time/ARMY_CALC_MIN;
  if(t<200){
   for(side=0;side<2;side++){
    for(i=0;i<11;i++){
     Army *a=&maindata.army[side][i];
     a->state[t] = leader_cell((int)sizeof(group_info[0]) * side, (maindata.army[side] + i)->leader);
     maindata.army[side][i].soldier[t]=(maindata.army[side] + i)->morale;
    }
   }
   {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    const PlayerCell *player = DW2_MAIN_UNIT(const PlayerCell, maindata.dw2_player_off);
#else
    const PlayerCell *player = (const PlayerCell *)maindata.w3e30;
#endif
    maindata.army[0][11].state[t] = pack_map_cell(player->cell_x, player->cell_z);
   }
  }
 }
 g=group_info[0];
 for(side=0;side<2;side++)
  for(i=0;i<12;i++)clear_army_totals(&maindata.army[side][i]);
 for(side=0;side<2;side++)
  for(i=0;i<255;i++,g++)
   if(g->dead==0){add_army_power(&maindata.army[side][g->army],g->power);add_army_member(&maindata.army[side][g->army]);}
 for(side=0;side<2;side++){
  a=maindata.army[side];
  for(i=0;i<12;i++,a++){
   if(a->inactive==0&&a->leader!=maindata.leader){
    g=&group_info[side][a->leader];
    eng=a->engaged;mor=a->morale;max=0;
    for(k=0;k<12;k++)if((eng>>k)&1)if(maindata.army[side^1][k].morale>=max)max=maindata.army[side^1][k].morale;
    if(max/100-(short)mor/100>=3&&g->type==2){
     if(a->w26c==0&&check_dead_for_leader(g)==0){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
      if(side==0)set_situation_data((DW2_REL(g->data)->side^1)==0?27:26,DW2_REL(g->data)->name,0,g->x,g->z);
#else
      if(side==0)set_situation_data((g->data->side^1)==0?27:26,g->data->name,0,g->x,g->z);
#endif
      a->kind=1;
      if(g->level<3){
       a->kind=0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
       if(side==0)set_situation_data(rand()%3+31,DW2_REL(g->data)->name,0,g->x,g->z);
#else
       if(side==0)set_situation_data(rand()%3+31,g->data->name,0,g->x,g->z);
#endif
      }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
      else if((rand()&3)==0&&side==0)set_situation_data(rand()%3+28,DW2_REL(g->data)->name,0,g->x,g->z);
#else
      else if((rand()&3)==0&&side==0)set_situation_data(rand()%3+28,g->data->name,0,g->x,g->z);
#endif
     }
     a->w26c=(a->w26c+1)%ARMY_CALC_2MIN;
    }
    else a->kind=2;
   }
  }
 }
 a=maindata.army[0];
 for(side=0;side<2;side++){
  for(i=0;i<12;i++,a++){
   if(a->engaged){
    a->w268++;
    if(a->w268>a->w25c*ARMY_CALC_2S)a->w268-=a->w25c*ARMY_CALC_2S;
   }
   else a->w268=0;
  }
 }
}
