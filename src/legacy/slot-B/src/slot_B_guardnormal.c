struct Data {unsigned char pad[16],kind,style,state,type;};
struct Group {float pos[2],unused[2],target[2],angle;unsigned char direction,pad29,from[2],pad32[16],side,mode,mode2,target_unit,unit_index,health,flags,pad55[21];struct Data*data;};
extern int check_base_pos(struct Group*),get_move_target(struct Group*,float*,int),move_base(struct Group*,unsigned char*,int);
extern int move_to_target(struct Group*,int);
extern int check_near_group_detour(struct Group*,int,unsigned char*,unsigned char*,int,float);
static inline float wrap(float a){if(a>3.14159265f)a-=6.2831853f;else if(a<=-3.14159265f)a+=6.2831853f;return a;}
void guard_algo_normal(struct Group*g,int enemy){unsigned char found;float range;
 if(check_base_pos(g)){float angle=(g->direction*45.0f)*3.14159265f/180.0f;g->angle=wrap(angle);}
 else if(g->data->state!=5){if(!get_move_target(g,g->target,0))move_base(g,g->from,0);else move_to_target(g,g->flags);}
 if(g->data->state==8)range=2250000.0f;
 else if((unsigned)(g->data->kind-1)<2||g->data->state==5||g->data->state==7)range=9000000.0f;
 else range=64000000.0f;
 if(check_near_group_detour(g,enemy,&g->target_unit,&found,0,range)&&found==255)g->mode=1;
}
