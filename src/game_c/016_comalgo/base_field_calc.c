#include "ee_macros.h"
struct Data{char pad[18];unsigned char state;};
struct Group{float pos[2],prev[2],target[2];char pad[10];unsigned char x,z;char pad2[3];unsigned char block;char pad3[14];unsigned char flags;char pad4[21];struct Data*data;};
extern unsigned char block_data[80][80];extern int fptosi(float);
#define CELL(g,i) block_data[(g)->x*5+(i)/5][(g)->z*5+(i)%5]

void base_field_calc(struct Group*g,float*pos){float relative[2];int cell[2],index,i,found;
 g->x=fptosi(pos[0])/5000;g->z=fptosi(pos[1])/5000;
 relative[1]=pos[1]-g->z*5000.0f;relative[0]=pos[0]-g->x*5000.0f;
 cell[0]=fptosi(ee_div_s(relative[0],1000.0f));cell[1]=fptosi(ee_div_s(relative[1],1000.0f));index=cell[0]*5+cell[1];
 if(g->data->state==4){g->block=index;if(!(CELL(g,index)&1))g->flags=1;else if(!(CELL(g,index)&2))g->flags=2;else g->flags=0;}
 else {found=0;if(!(CELL(g,index)&128)){if(!(CELL(g,index)&1)){g->block=index;g->flags=1;found=1;}else if(!(CELL(g,index)&2)){g->block=index;g->flags=2;found=1;}}
 if(!found){
  for(i=1;i<25;i++,index++){index%=25;if(!(CELL(g,index)&128)){if(!(CELL(g,index)&1)){g->block=index;g->flags=1;break;}else if(!(CELL(g,index)&2)){g->block=index;g->flags=2;break;}}}
  g->target[0]=g->x*5000.0f+(g->block/5U)*1000.0f+500.0f;
  g->target[1]=g->z*5000.0f+(g->block%5U)*1000.0f+500.0f;
 }}
}
