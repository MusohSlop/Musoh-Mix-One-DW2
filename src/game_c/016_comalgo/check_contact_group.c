#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
struct Def240{unsigned char pad[16],kind,style;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit240{float x,z;unsigned char pad0[22],from[2],pad1[16],team,pad2[4],mode,flags,pad3[21];DW2_REL32(struct Def240) definition;};
#else
struct Unit240{float x,z;unsigned char pad0[22],from[2],pad1[16],team,pad2[4],mode,flags,pad3[21];struct Def240*definition;};
#endif
struct Enemy240{unsigned char active,pad,point[2],flags,dead,mode,style;float x,z;};
struct Main240{unsigned char pad[0x3e38],player;};
extern struct Enemy240*enemy_for_check;
extern struct Main240 maindata;
extern unsigned char field_wall_data[33][33];
extern int check_influence(struct Unit240*,struct Enemy240*,int);
extern void army_under_battle(struct Unit240*,int);
static inline int HasWall(int cell){if(cell&8)return 1;return 0;}
static inline int ContactAllowed(struct Unit240*p,int flags,int mode,int cell){int allow;
 allow=0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if((unsigned)(DW2_REL(p->definition)->style-2)<2)allow=1;
#else
 if((unsigned)(p->definition->style-2)<2)allow=1;
#endif
 else if(mode){if(flags){if(p->flags&flags)allow=1;else allow=HasWall(cell);}}
 else{
  if(!flags)allow=1;
  else if(p->flags&1){if(flags&2)allow=0;else allow=1;}
  else {if(flags&1)allow=0;else allow=1;}
 }
 return allow;
}
int check_contact_group(struct Unit240*p,int index,int mode){
 int result=0,allow;struct Enemy240*enemy=&enemy_for_check[index];
 int cell=field_wall_data[p->from[0]*2+1][p->from[1]*2+1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if((cell&4)&&((unsigned)(DW2_REL(p->definition)->style-2)<2))goto done;
#else
 if((cell&4)&&((unsigned)(p->definition->style-2)<2))goto done;
#endif
 if(field_wall_data[enemy->point[0]*2+1][enemy->point[1]*2+1]&4)goto done;
 if(enemy->dead)goto done;
 allow=ContactAllowed(p,enemy->flags,mode,cell);
 if(allow&&check_influence(p,enemy,mode)){
  if((p->mode==145&&enemy->mode==145)||(p->mode<145&&enemy->mode<145)){
   float dx=p->x-enemy->x,dz=p->z-enemy->z;
   float distance=dx*dx+dz*dz,limit;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   if(DW2_REL(p->definition)->style==2)limit=36000000.0f;
#else
   if(p->definition->style==2)limit=36000000.0f;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   else if(DW2_REL(p->definition)->style==3)limit=36000000.0f;
#else
   else if(p->definition->style==3)limit=36000000.0f;
#endif
   else limit=1000000.0f;
   if(distance<limit)result=1;
  }
 }
done:
 if(result){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(p->team==1&&DW2_REL(p->definition)->kind<5&&index!=maindata.player&&mode){
#else
  if(p->team==1&&p->definition->kind<5&&index!=maindata.player&&mode){
#endif
   if(check_contact_group(p,maindata.player,mode))result=0;
  }
  army_under_battle(p,index);
 }
 return result;
}
