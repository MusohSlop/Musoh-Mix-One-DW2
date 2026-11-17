typedef unsigned char u8;
typedef struct {float x,z;u8 pre[22],cell[2],gap[16];u8 side,mode,unknown,target,index,unit,health,gap2[2],hidden,gap3[6];int points;u8 tail[8];u8*data;} Group;
extern Group group_info[2][255];extern u8 field_wall_data[33][33],*unit_group,maindata[];
extern int set_situation_data(int,int,int,float,float);
extern void change_player_service_point(int);
static inline Group*get_group(int side,int id){return &group_info[side][id];}
static inline void point(u8*d,int*out){out[0]=d[6]>>4;out[1]=d[6]&15;}
static inline Group*target_group(Group*g){Group*t;if(g->unit<145){u8*u=unit_group+unit_group[g->unit*5344+25]*5344;int index=*(short*)(u+5330);if(index<255)return get_group(u[5328],index);}t=get_group(g->side^1,g->target);return t;}
static inline Group*leader(Group*g){if(g->data[16]>=5)return get_group(g->side,g->data[15]);return g;}
static inline int dead_down(Group*g){int result=0;if(g->unit<145){u8*q=unit_group+g->unit*5344;if(q[28]){unsigned int*r=*(unsigned int**)(q+116);if((*r&64)||q[29]==0)result=1;}}else result=g->hidden!=0;if(result){int kind=g->data[19];if(kind==1||kind==2||kind==4)result=0;}return result;}
static inline int killed_player(Group*g){int r=1;if(g->unit<145){if(*(unsigned short*)(unit_group+g->unit*5344+24)!=0x9000)r=0;}else r=g->target==maindata[0x3e38];return r;}
static inline int Clamp(int maximum,int value){int result=maximum;if(value<=maximum)result=value;return result;}
void close_io_field(Group*self){int pos[2],mask,message,i,x,y;int hasTarget=1;Group*g;point(self->data,pos);if(self->side==0){mask=16;message=53;}else{mask=32;message=15;}x=pos[0];y=pos[1];field_wall_data[x*2+1][y*2+1]&=~mask;
 g=group_info[self->side];for(i=254;i>=0;i--,g++)if(!g->hidden&&g->data[16]==6&&g->cell[0]==x&&g->cell[1]==y)g->mode=4;
 if(self->unit<145){if(unit_group[self->unit*5344+25]==145)hasTarget=0;}else if(self->target==255)hasTarget=0;
    if (hasTarget) {
        Group *message_target = leader(target_group(self));

        if (!dead_down(message_target)) {
            set_situation_data(message, message_target->data[10], 0, self->x, self->z);
        }
        if (killed_player(self)) {
            change_player_service_point(100);
        } else {
            Group *opponent_leader = leader(get_group(self->side ^ 1, self->target));
            int value = Clamp(99999, opponent_leader->points + 100);
            opponent_leader->points = value;
        }
    }
}
