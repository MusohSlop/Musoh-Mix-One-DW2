#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's list and pobj pointers (general_object_clip2's Gobject); its vectors from 0x20
   (0x30 on x86-64) 16-aligned as 058_mobcon.h's Gobj has them */
typedef struct Object {struct Object *prev;struct Object *next;void *dw2_pobj;char pad[4];unsigned char type;char pad2[10];unsigned char id;unsigned flags;char dw2_a20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad3[24];float y;} Object;
#else
typedef struct Object {int unused;struct Object *next;char pad[8];unsigned char type;char pad2[10];unsigned char id;unsigned flags;char pad3[24];float y;} Object;
#endif
typedef struct {int active,id,frame;Object *base,*arm;float armY;Object *weight;float weightY;Object *stone;float yaw,pitch,speed;int timer;char gap[20];int state;} Catapult;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 059_evefunc.h's MotEveData: the catapults after the 20 ship pointers, at 0x440 on x86-64 */
extern struct {char pad[928];void *dw2_ships[20];Catapult catapults[7];} _sMotEveData;
#else
extern struct {char pad[1008];Catapult catapults[7];} _sMotEveData;
#endif
extern Object *pGobjHead;
static inline float wrap(float v){float result;if(v>3.14159265f)result=v-6.2831853f;else{result=v;if(result<=-3.14159265f)result+=6.2831853f;}return result;}
void g_EventShootCatapult(short *command){
 Catapult *c=_sMotEveData.catapults;int i;Object *o;
 for(i=0;i<7;i++,c++)if(!c->active){
  c->active=1;c->yaw=-(float)command[2];c->pitch=-(float)command[3];
  c->yaw=c->yaw*3.14159265f/180.0f;c->yaw=wrap(c->yaw);
  c->pitch=c->pitch*3.14159265f/180.0f;c->pitch=wrap(c->pitch);
  c->speed=(float)command[4];c->timer=command[5];c->id=command[1];c->state=0;c->frame=0;
  for(o=pGobjHead;o;o=o->next)if(o->id==c->id){
   o->flags=(o->flags&~0x20000)|0x40000;
   switch(o->type){case 0:c->base=o;break;case 1:c->arm=o;c->armY=o->y;break;case 2:c->weight=o;c->weightY=o->y;break;case 3:c->stone=o;break;}
  }
  return;
 }
}
