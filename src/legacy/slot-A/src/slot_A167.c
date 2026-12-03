#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[30];u8 row,col;char gap[17];u8 side;char gap2[7];u8 dead;char gap3[18];DW2_REL32(u8) state;} Info;
#else
typedef struct {char pad[30];u8 row,col;char gap[17];u8 side;char gap2[7];u8 dead;char gap3[18];u8*state;} Info;
#endif
typedef struct {char pad[192];Info*info;int timer,visible;char tail[4];} GroupBuff;
extern GroupBuff group_buff[2][255];
extern struct {char pad[384];Info*info;int timer,visible;} pgroup_buff;
extern u8 field_wall_data[33][33];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void move_minimap_group_unit(void){Info*first=pgroup_buff.info;GroupBuff*b;int i,j;if(!first->dead&&!(field_wall_data[first->row*2+1][first->col*2+1]&4))pgroup_buff.visible=1;else pgroup_buff.visible=0;b=group_buff[0];for(i=0;i<2;i++)for(j=0;j<255;j++,b++){Info*p=b->info;if(!p->dead){u8*state=DW2_REL(p->state);if(state[16]&&p->row<16&&p->col<16&&!(field_wall_data[p->row*2+1][p->col*2+1]&4)){b->visible=1;if(p->side==2||state[16]==1)b->timer=(b->timer+1)%120;else b->timer=0;}else b->visible=0;}else b->visible=0;}}
#else
void move_minimap_group_unit(void){Info*first=pgroup_buff.info;GroupBuff*b;int i,j;if(!first->dead&&!(field_wall_data[first->row*2+1][first->col*2+1]&4))pgroup_buff.visible=1;else pgroup_buff.visible=0;b=group_buff[0];for(i=0;i<2;i++)for(j=0;j<255;j++,b++){Info*p=b->info;if(!p->dead){u8*state=p->state;if(state[16]&&p->row<16&&p->col<16&&!(field_wall_data[p->row*2+1][p->col*2+1]&4)){b->visible=1;if(p->side==2||state[16]==1)b->timer=(b->timer+1)%120;else b->timer=0;}else b->visible=0;}else b->visible=0;}}
#endif
