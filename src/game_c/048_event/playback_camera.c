/* Draft imported from legacy dw2-worktrees/slot-C/src/slot_C155.c (wave 2, n5c). */
#include "ee_float.h"
typedef struct Camera155 {char pad0[0x28];float roll;char pad2c[4];float position[4],target[4];char gap50[0x44];float fov;} Camera155;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Manager155 {char pad[__SIZEOF_POINTER__ == 8 ? 0x80c : 0x6f4];int wide;} Manager155;   /* (059_evefunc.h MotEveData: 0x6f4 at 0x80c on x86-64) */
#else
typedef struct Manager155 {char pad[0x6f4];int wide;} Manager155;
#endif
extern Manager155*g_EventGetManagerPtr(void);
extern float normalize_ang(float);
static __inline__ float Curve(float *c,float t){return c[0]*t*t*t+c[1]*t*t+c[2]*t+c[3];}
void playback_camera(const unsigned char *data,Camera155*view,float frame){
 float coefficient[4];unsigned int count,i;float length;Manager155*manager;
 manager=g_EventGetManagerPtr();data+=4;count=*(unsigned int*)data;data+=4;{unsigned int n=*(unsigned int*)data;data+=4;length=n;}
 if(frame>length)frame=length-1.0f;
 for(i=0;i<count;i++){
  int kind=data[1],stride=data[2],keys=data[3];const float*values;float start=0,end,t,value;unsigned int index;
  data+=4;values=(const float*)data;
  if(stride==1){end=length;coefficient[0]=0;coefficient[1]=0;coefficient[2]=0;coefficient[3]=values[0];}
  else{
   for(index=0;EE_NUMBER(values[index])<=frame;index+=stride);  /* (PC: a key the EE reads as its largest number: ee_float.h) */
   if(index)start=*(values+index-stride);
   {float d=values[index+4],a=values[index+1],b=values[index+2],c=values[index+3];coefficient[0]=a;coefficient[1]=b;coefficient[2]=c;coefficient[3]=d;}end=values[index];
  }
  t=(frame-start)/(end-start);value=Curve(coefficient,t);
  switch(kind){
   case 9:view->position[0]=value;break;
   case 10:view->position[1]=value;break;
   case 11:view->position[2]=value;break;
   case 12:view->target[0]=value;break;
   case 13:view->target[1]=value;break;
   case 14:view->target[2]=value;break;
   case 15:
    if(manager) {
     if(!manager->wide) view->fov=value*180.0f/3.1415927410125732f*1.3300000429153442f;
     else view->fov=value*180.0f/3.1415927410125732f*1.8600000143051147f;
    } else view->fov=value*180.0f/3.1415927410125732f*1.8600000143051147f;
    break;
   case 16:view->roll=normalize_ang(-value*3.1415927410125732f/180.0f);break;
  }
  data+=stride*keys*4;
 }
}
