typedef struct Leader{unsigned char pad[0x11];unsigned char type,state,kind;}Leader;
typedef struct Group{unsigned char pad[0x1c];unsigned char heading,pad1;unsigned short pos;unsigned char pad2[2];unsigned short base;unsigned char pad3[4];short stamina;unsigned char pad4[7];unsigned char state,mode,target;unsigned char pad5[24];Leader*leader;}Group;
extern Group group_info[2][255];extern unsigned char dir_to_block[][4];
extern int move_base(Group*,unsigned char*,int),check_contact_group(Group*,int,int);
extern void battle_algo(Group*,Group*);
void common_algo_battle(Group*g,int side){unsigned char out[2];Leader*l=g->leader;if(l->type!=2&&l->type!=3)g->stamina+=4;if(g->stamina>6000){g->stamina=6000;g->state=3;if(!g->mode||g->leader->state==1||g->leader->state==3||g->leader->state==6){if(g->pos==g->base){out[0]=((unsigned char*)&g->base)[0]-dir_to_block[g->heading][0];out[1]=((unsigned char*)&g->base)[1]-dir_to_block[g->heading][2];if(!move_base(g,out,0)){g->stamina=0;g->state=0;}}}}else{if(check_contact_group(g,g->target,0))battle_algo(g,&group_info[side][g->target]);else g->state=1;}}
