typedef unsigned char U8;typedef unsigned short U16;
union Coord370 { U8 v[2];U16 whole; };
struct Def370{U8 pad0[16],kind,style,type,pad1[2],group;};
struct Unit370{float pos[2],prev[2],target[2];U8 pad0[4],dir,nextDir;union Coord370 from,cache,dest,next;U8 units,bit;U16 timer,hp,current,max;U8 team,moveMask,wait,moraleType,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;U16 timer2,totalKills;int score;U8 pad5[6],failed,pad6;struct Def370*definition;};
struct EnemySnapshot374 {
    U8 state, code, row, col;
    U8 fieldMask, dead, group, style;
    float x, z;
};
struct Player374{U8 pad[160];float x,y,z;};
struct Main374{U8 pad[0x3e30];struct Player374*player;U8 pad2[4],index;};
extern struct Main374 maindata;
extern struct EnemySnapshot374*enemy_for_check;
extern struct Unit370 group_info[2][255];extern U8 field_wall_data[33][33];
extern int check_around_field(struct Unit370*,int,int),check_influence(struct Unit370*,struct EnemySnapshot374*,int);
static __inline__ int allow374(struct Unit370*p,U8 flags,int mode){
 int allow=0;
 if((unsigned)(p->definition->style-2)<2)allow=1;
 else if(mode){if(flags){if(p->flags&flags)allow=1;else{allow=1;if(!(field_wall_data[p->from.v[0]*2+1][p->from.v[1]*2+1]&8))allow=0;}}}
 else{if(!flags)allow=1;else{if(p->flags&1){allow=1;if(flags&2)allow=0;}else{allow=1;if(flags&1)allow=0;}}}
 return allow;
}
int check_near_group_detour(struct Unit370*p,int team,U8*out,U8*alternate,int mode,float limit){
 int primary=1,secondary,found,i;struct EnemySnapshot374*enemy;float nearest,distance;
 if(p->definition->type!=2&&p->definition->type!=5&&p->definition->type!=7&&p->definition->type!=4&&p->definition->type!=8)primary=0;
 *alternate=255;*out=255;secondary=1;found=0;
 if(!(field_wall_data[p->dest.v[0]*2+1][p->dest.v[1]*2+1]&4)&&check_around_field(p,team,mode)){
  nearest=limit;
  if(p->team==1&&p->definition->kind<5){
   enemy=&enemy_for_check[maindata.index];
   if(allow374(p,enemy->fieldMask,mode)){
    float dz=p->target[1]-maindata.player->z,dx=p->target[0]-maindata.player->x;
    distance=dx*dx+dz*dz;
    if(distance<nearest&&check_influence(p,&enemy_for_check[maindata.index],mode)){*out=maindata.index;found=1;}
   }
  }
  if(!found){
   for(i=0,enemy=enemy_for_check;i<255;i++,enemy++){
    if(enemy->dead)continue;
    if(!secondary&&(unsigned)(enemy->code-3)<2)continue;
    if(!primary&&!allow374(p,enemy->fieldMask,mode))continue;
    {float dx=p->target[0]-enemy->x,dz=p->target[1]-enemy->z;distance=dx*dx+dz*dz;}
    if(primary){if(allow374(p,enemy->fieldMask,mode)&&distance<limit&&check_influence(p,enemy,mode)){primary=0;nearest=limit;}}
    else if(secondary&&(unsigned)(enemy->code-3)>=2&&distance<limit&&check_influence(p,enemy,mode)){secondary=0;nearest=limit;}
    if(distance<nearest&&check_influence(p,enemy,mode)){
     nearest=distance;if(primary)*alternate=i;else{*out=i;found=1;}
    }
   }
  }
 }
 if(*alternate!=255){
  if(found)*alternate=255;
  else{if(group_info[team][*alternate].mode<145&&!group_info[team][*alternate].flags)*alternate=255;found=1;}
 }
 return found;
}
