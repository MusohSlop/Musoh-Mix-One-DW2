typedef unsigned char u8;typedef unsigned short u16;
typedef struct {char pad[28];unsigned flags;} Model;
typedef struct {char pad[12];Model *model;char pad2[13];u8 kind;} Falling;
typedef struct {char pad[16];float x,y,z;char pad2[44];Falling *fall;char pad3[8];u8 kind;char pad4[5];u16 frame,limit;} FallWork;
extern unsigned char maindata[];
extern void GetViewPos(float *);
extern int rand(void),fptosi(float);
int SetFallenMobjPre(FallWork *work){
 Model *model=work->fall->model;
 if(work->fall->kind==6){model->flags=(model->flags&~0x20000)|0x40000;return 0;}
 if(maindata[16017]==2){
  float position[3];GetViewPos(position);
  if(fptosi(position[0]/5000.0f)!=11)return 1;
  if(fptosi(position[2]/5000.0f)!=3)return 1;
  if(work->frame++ > work->limit){model->flags&=~0x20000;work->x=50;work->y=-20;work->z=0;return 0;}
 }else if(work->frame++ > work->limit){
  model->flags&=~0x20000;
  if(maindata[16017]==7){
   if(work->kind==6)work->x=(float)(rand()%5)+10.0f;
   else work->x=-8.0f-(float)(rand()%5);
   work->y=-20;work->z=0;
  }else{work->x=0;work->y=-20;work->z=-12.0f-(float)(rand()%6);}
  return 0;
 }
 return 1;
}
