typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the event robot's model is the battle unit and its motion the unit's frame (048_event.h): their
   pointers named, the frame's 0x40 16-aligned; the robot's list node's pointers named, its parameters at 0x2b0
   and callbacks at 0x2d0 on x86-64 (include/dw2_listobj.h) */
typedef struct Motion100 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float frame;char pad[0x1c];void *dw2_p20[6];struct Motion100 *weapon;char gap[4];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_gap40[4];float angle;char gap2[8];float position[4];} Motion100;
typedef struct Model100 {char pad[0x14];u8 id,pad15,visible,kind,pad18,pad19,state,pad1b,flag1c,flag1d;char pad1e[7];u8 model,a,b,type,flag29,c;char gap[0x25];Motion100 motion;} Model100;
typedef struct Parameters104 {char pad[16];u8 first,second;char tail[14];} Parameters104;
typedef struct Evrob100 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char header[0x8];void *dw2_next,*dw2_prev;Model100 model;char gap[96]; void *dw2_p120[3]; char dw2_gap_12c[4]; char dw2_a130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_gap_130[220];void *dw2_p1fc;char dw2_gap200[0x1c];void *dw2_p21c;char dw2_gap220[0x30];Parameters104 parameters;void(*update)(struct Evrob100*),(*draw)(struct Evrob100*);} Evrob100;
#else
typedef struct Motion100 {float frame;char pad[0x34];struct Motion100 *weapon;char gap[8];float angle;char gap2[8];float position[4];} Motion100;
typedef struct Model100 {char pad[0x14];u8 id,pad15,visible,kind,pad18,pad19,state,pad1b,flag1c,flag1d;char pad1e[7];u8 model,a,b,type,flag29,c;char gap[0x25];Motion100 motion;} Model100;
typedef struct Parameters104 {char pad[16];u8 first,second;char tail[14];} Parameters104;
typedef struct Evrob100 {char header[0x10];Model100 model;char gap[0x1a0];Parameters104 parameters;void(*update)(struct Evrob100*),(*draw)(struct Evrob100*);} Evrob100;
#endif
extern unsigned char unit_data_table[256][7];
extern void dismount_horse(Model100*),init_motion_table(Motion100*,int),change_motion_type(Motion100*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int RideHorse(Model100*,void*);   /* (the horse: 0 here) */
#else
extern int RideHorse(Model100*,int);
#endif
extern float get_height2(float*,float*,int*,int);
extern void set_motion(float,int,Motion100*);
static __inline__ void Setup(Evrob100 *object,u16 id,u16 type,u8 horse,s8 bodytype,u8 motion,u8 loop,s8 horsetype,u8 horsemotion,float x,float y,float z,float angle,float frame,float horseframe)
{
 Model100 *model=&object->model;
 Motion100 *work=&object->model.motion,*weapon;
 float normal[4];int ground;
 if(model->motion.weapon)dismount_horse(model);
 model->id=id;
 model->motion.position[0]=x;model->motion.position[1]=y;model->motion.position[2]=z;
 model->flag1c=0;model->motion.position[3]=1.0f;
 model->kind=6;model->visible=1;model->flag1d=1;
 model->motion.position[1]=get_height2(model->motion.position,normal,&ground,1);
 model->motion.angle=angle;
 model->model=unit_data_table[type][0];
 model->a=unit_data_table[type][2];
 model->b=unit_data_table[type][3];
 model->c=unit_data_table[type][5];
 model->type=unit_data_table[type][4];
 if(bodytype>0){model->type=bodytype;init_motion_table(work,model->type);}
 if(frame<1.0f)frame=1.0f;
 set_motion(frame,motion,work);
 if(horse) {
  if(RideHorse(model,0)) {
   weapon=work->weapon;
   if(horsetype>0) {
   if(horsetype==26)change_motion_type(weapon,26);else change_motion_type(weapon,-1);
   if(horseframe<1.0f)horseframe=1.0f;
   set_motion(horseframe,horsemotion,weapon);
   }
  }
 }else work->weapon=0;
 model->state=loop?3:2;model->flag29=0;
}

extern Evrob100 *EvrobLiveID[50];
extern Evrob100 *getList(int);
extern void set_evrob(Evrob100*),draw_evrob(Evrob100*);
static __inline__ void SetMasks(Parameters104 *p){p->second=p->first=31;}
void init_evrob(u16 id,u16 type,u8 horse,s8 bodytype,u8 motion,u8 loop,s8 horsetype,u8 horsemotion,float x,float y,float z,float angle,float frame,float horseframe)
{
 Evrob100 *object;
 if(!EvrobLiveID[id]){object=getList(5);if(!object)return;EvrobLiveID[id]=object;}
 else object=EvrobLiveID[id];
 Setup(object,id,type,horse,bodytype,motion,loop,horsetype,horsemotion,x,y,z,angle,frame,horseframe);
 SetMasks(&object->parameters);
 object->update=set_evrob;object->draw=draw_evrob;
}
