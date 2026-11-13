typedef unsigned char u8;
typedef struct {float x,z;u8 pre[22],cell[2],gap[16];u8 side,mode,unknown,target,index,unit,health,gap2[2],hidden,gap3[6];int points;u8 tail[8];u8*data;} Group;
extern Group group_info[2][255];extern u8 field_wall_data[33][33],*unit_group,maindata[];
extern void set_situation_data(int,int,int,float,float),change_player_service_point(int);
static inline Group*get_group(int side,int id){return (Group*)((char*)group_info+(side*sizeof(group_info[0])+id*sizeof(Group)));}
static inline void point(u8*d,int*out){out[0]=d[6]>>4;out[1]=d[6]&15;}
static inline int has_target(Group*g){int r=1;if(g->unit<145){if(unit_group[g->unit*5344+25]==145)r=0;}else if(g->target==255)r=0;return r;}
static inline Group*target_group(Group*g){Group*t;if(g->unit<145){u8*u=unit_group+unit_group[g->unit*5344+25]*5344;int index=*(short*)(u+5330);if(index<255)return get_group(u[5328],index);}t=get_group(g->side^1,g->target);return t;}
static inline Group*leader(Group*g){if(g->data[16]>=5)return get_group(g->side,g->data[15]);return g;}
static inline int dead_down(Group*g){int result=0;if(g->unit<145){u8*q=unit_group+g->unit*5344;if(q[28]){unsigned int*r=*(unsigned int**)(q+116);if((*r&64)||q[29]==0)result=1;}}else result=g->hidden!=0;if(result){int kind=g->data[19];if(kind==1||kind==2||kind==4)result=0;}return result;}
static inline int killed_player(Group*g){int r=1;if(g->unit<145){if(*(unsigned short*)(unit_group+g->unit*5344+24)!=0x9000)r=0;}else r=g->target==maindata[0x3e38];return r;}
void close_io_field(Group*self){int pos[2],mask,message,i,x,y;Group*g;point(self->data,pos);if(self->side==0){mask=16;message=53;}else{mask=32;message=15;}x=pos[0];y=pos[1];field_wall_data[x*2+1][y*2+1]&=~mask;
 g=group_info[self->side];for(i=254;i>=0;i--,g++)if(!g->hidden&&g->data[16]==6&&g->cell[0]==x&&g->cell[1]==y)g->mode=4;
 if(has_target(self)){
  g=leader(target_group(self));
  if(!dead_down(g))set_situation_data(message,g->data[10],0,self->x,self->z);
  if(killed_player(self))change_player_service_point(100);
  else{int value;g=leader(get_group(self->side^1,self->target));value=g->points+100;if(value>99999)value=99999;g->points=value;}
 }
}
