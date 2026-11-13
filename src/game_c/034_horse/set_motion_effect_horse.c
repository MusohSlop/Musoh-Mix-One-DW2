typedef struct {float matrix[4][4];} Matrix;
typedef struct {Matrix *frames[2];char pad[136];} Bone;
typedef struct {char pad[128];Bone bones[64];} Render;
typedef struct {char pad[12];Render*render;char gap[28];short hp;char gap2[8450];float height;char gap3[168];unsigned flags;} Horse;
typedef struct {unsigned flags;char gap[6];unsigned short sound,event;} Motion;
typedef struct {float frame;char gap[32];Motion*motion;char gap2[12];Horse*horse;char gap3[4];short id;char gap4[274];float pos[4];char gap5[48];unsigned char active;} Model;
extern int fptosi(float),rand(void);
extern void msSeOn3D(int,unsigned short,unsigned char,float*);
extern void effect_smoke(void*,unsigned short,unsigned short,unsigned short,unsigned short,float);
extern void effect_sibuki(void*,unsigned short,unsigned short,unsigned short,unsigned short,float);
static __inline__ void Position(float*v,Matrix*m){v[0]=m->matrix[3][0];v[1]=m->matrix[3][1];v[2]=m->matrix[3][2];v[3]=1.0f;}
static __inline__ void Running(Model*m,Horse*h,int terrain,float*p,float*q){int sound;int frame=fptosi(m->frame);if(frame<5)return;if(frame>=30)return;if(rand()&3)return;
  sound=h->height<128.0f?48:96;
  {int buffer=*(int*)0x70003ffc^1;Matrix*a=h->render->bones[16].frames[buffer],*b=h->render->bones[19].frames[buffer];Position(p,a);Position(q,b);}
  switch(terrain){case 0:effect_smoke(p,166,153,134,sound,60.0f);effect_smoke(q,166,153,134,sound,60.0f);break;case 3:effect_sibuki(p,150,160,180,sound,60.0f);effect_sibuki(q,150,160,180,sound,60.0f);break;}
}
void set_motion_effect_horse(Model*m){
 float p[4] __attribute__((aligned(16))),q[4] __attribute__((aligned(16)));
 Horse*h=m->horse;int terrain,sound,bone,alpha,category;long frame;
 if(!m->active||!h||h->hp<=0)return;
 terrain=(h->flags&0x60)>>5;
 if(fptosi(m->frame)==m->motion->event){category=m->motion->sound;msSeOn3D(0,category,rand()%4+58,m->pos);}
 if(m->id>=8&&m->id<=9)Running(m,h,terrain,p,q);
 if(m->motion->flags&0x80){
  switch(fptosi(m->frame)){case 2:sound=60;bone=16;break;case 8:sound=61;bone=19;break;case 13:sound=62;bone=4;break;case 25:sound=63;bone=7;break;default:sound=-1;bone=0;break;}
  if(sound==-1)return;
  alpha=h->height<128.0f?48:96;
  Position(p,h->render->bones[bone].frames[*(int*)0x70003ffc^1]);
  switch(terrain){case 0:effect_smoke(p,166,153,134,alpha,60.0f);break;case 3:effect_sibuki(p,150,160,180,alpha,60.0f);break;}
 }else if(m->motion->flags&0x100){switch(fptosi(m->frame)){case 1:sound=61;break;case 21:sound=62;break;default:sound=-1;break;}}
 else if(m->id==3){switch(fptosi(m->frame)){case 15:sound=60;break;case 25:sound=61;break;case 33:sound=62;break;case 45:sound=63;break;default:sound=-1;break;}}
 else if(m->id==4){switch(fptosi(m->frame)){case 15:case 45:sound=60;break;case 23:case 50:sound=61;break;case 26:case 62:sound=62;break;case 40:sound=63;break;default:sound=-1;break;}}
 else if(m->id==5){switch(fptosi(m->frame)){case 10:case 36:sound=60;break;case 19:case 49:sound=61;break;case 24:case 56:sound=62;break;case 31:sound=63;break;default:sound=-1;break;}}
 else if(m->id==6){switch(fptosi(m->frame)){case 8:case 34:sound=60;break;case 14:case 37:sound=61;break;case 21:case 49:sound=62;break;case 26:sound=63;break;default:sound=-1;break;}}
 else sound=-1;
 if(sound!=-1){category=terrain==3?12:10;msSeOn3D(2,category,sound,m->pos);}
}
