struct Def240{unsigned char pad[16],kind,style;};
struct Unit240{float x,z;unsigned char pad0[22],from[2],pad1[16],team,pad2[4],mode,flags,pad3[21];struct Def240*definition;};
struct Enemy240{unsigned char active,pad,point[2],flags,dead,mode,style;float x,z;};
struct Main240{unsigned char pad[0x3e38],player;};
extern struct Enemy240*enemy_for_check;
extern struct Main240 maindata;
extern unsigned char field_wall_data[33][33];
extern int check_influence(struct Unit240*,struct Enemy240*,int);
extern void army_under_battle(struct Unit240*,int);
int check_contact_group(struct Unit240*p,int index,int mode){
 int result=0,allow;struct Enemy240*enemy=&enemy_for_check[index];
 unsigned char cell=field_wall_data[p->from[0]*2+1][p->from[1]*2+1];
 if((cell&4)&&((unsigned)(p->definition->style-2)<2))goto done;
 if(field_wall_data[enemy->point[0]*2+1][enemy->point[1]*2+1]&4)goto done;
 if(enemy->dead)goto done;
 allow=0;
 if((unsigned)(p->definition->style-2)<2)allow=1;
 else if(mode){if(enemy->flags){if(p->flags&enemy->flags)allow=1;else allow=(cell&8)!=0;}}
 else{
  if(!enemy->flags)allow=1;
  else if(p->flags&1){if(enemy->flags&2)allow=0;else allow=1;}
  else {if(enemy->flags&1)allow=0;else allow=1;}
 }
 if(allow&&check_influence(p,enemy,mode)){
  if((p->mode==145&&enemy->mode==145)||(p->mode<145&&enemy->mode<145)){
   float dx=p->x-enemy->x,dz=p->z-enemy->z,limit=1000000.0f;
   if(p->definition->style==2||p->definition->style==3)limit=36000000.0f;
   if(dx*dx+dz*dz<limit)result=1;
  }
 }
done:
 if(result){
  if(p->team==1&&p->definition->kind<5&&index!=maindata.player&&mode){
   if(check_contact_group(p,maindata.player,mode))result=0;
  }
  army_under_battle(p,index);
 }
 return result;
}
