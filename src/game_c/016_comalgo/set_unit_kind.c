#include "region.h"
struct Unit141{unsigned char pad0[8];signed char fieldx,fieldy,blockx,blocky;unsigned char pad1[8],mounted,pad2,kind;};
extern unsigned char field_wall_data[33][33],block_data[80][80];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int RideHorse(struct Unit141*,void*);   /* (the horse: 0 here) */
#else
extern int RideHorse(struct Unit141*,int);
#endif
void set_unit_kind(struct Unit141*p,unsigned kind){
 switch(kind){
 case 0:case 1:p->kind=1;break;
 case 2:p->kind=2;break;
 case 3:p->kind=3;break;
#if DW2_REGION >= DW2_REGION_US
 case 4:
  if(p->mounted){p->kind=1;break;}
  if(field_wall_data[p->fieldx*2+1][p->fieldy*2+1]&64)p->kind=1;
  else if(block_data[p->blockx][p->blocky]&1)p->kind=1;
  else{p->kind=4;if(!RideHorse(p,0))p->kind=1;}
  break;
#else
 case 4:if(p->mounted){p->kind=1;break;}
#endif
 case 5:
  if(field_wall_data[p->fieldx*2+1][p->fieldy*2+1]&64)p->kind=1;
  else if(block_data[p->blockx][p->blocky]&2){p->kind=4;if(!RideHorse(p,0))p->kind=1;}
  else p->kind=1;
  break;
 }
}
