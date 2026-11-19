#include "ee_macros.h"
extern int g_fSeEnable;
extern unsigned int uSndBatchCnt,uSndBatchBuf[];
extern int kesSndProcessBatch(int,unsigned int,unsigned int *);
static __inline__ void QueueSound(unsigned int word) {
 if(uSndBatchCnt>=127)kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);
 uSndBatchBuf[uSndBatchCnt++]=word;
}
static __inline__ void StopId(unsigned int channel,unsigned char id) {
 if(g_fSeEnable) {
  if(channel<8) QueueSound((channel<<25)|0x400f0000|(id<<7));
 }
}
extern int msSeIdTable[3];
static __inline__ void StopEnv(int index,unsigned char id) {
 if(id<32) {
  if((msSeIdTable[index]>>id)&1) {
   msSeIdTable[index]&=~(1U<<id);
   StopId(5,index*32+id);
  }
 }
}
static __inline__ int CheckEnv(int index,unsigned char id) {
 int result=0;
 if(id<32)if((msSeIdTable[index]>>id)&1)result=1;
 return result;
}

static __inline__ unsigned int ModifyWord(unsigned int channel,unsigned int shared,unsigned char value,unsigned int operation) {unsigned int body=shared|value|operation;return channel|body;}
static __inline__ void ModifyId(unsigned int channel,unsigned char volume,unsigned int pan,unsigned char pitch,unsigned char id) {
 if(g_fSeEnable) {
  /* FAKEMATCH: dead early store, not original intent. It makes pan_command the first pseudo
     copied in from ModifyId, so the pan word wins its global-alloc tie with volume_command
     (4 refs / 17 insns each) and takes s2, which bank then shares (original s2/s3). */
  unsigned int pan_command = 0;
  unsigned int bank=channel<<25;
  unsigned int shared=(pitch<<14)|(id<<7);
  unsigned int body = shared | volume | 0x50000000;
  unsigned int count = uSndBatchCnt;
  unsigned int volume_command = bank | body;
  if (count >= 127) {
   kesSndProcessBatch(1, count, uSndBatchBuf);
   count = uSndBatchCnt;
  }
  uSndBatchBuf[count++] = volume_command;
  uSndBatchCnt = count;
  pan_command = ModifyWord(bank, shared, pan, 0x60000000);
  QueueSound(pan_command);
 }
}

static __inline__ void ModifyEnv(int index,unsigned char volume,unsigned int pan,unsigned char id) {
 if(id<32) {
  if((msSeIdTable[index]>>id)&1)ModifyId(5,volume,pan,60,index*32+id);
 }
}

typedef struct {float x,y,z,w;} Vec;
typedef struct Point Point;
struct Point {
 Point *prev, *next;
 short type;
 short tone;
 unsigned short active;
 unsigned short channel; /* The queue uses its low byte. */
 Vec position, min, max;
};
extern Point *pSobjHead;
extern int gGameMode;
extern int env_timer __asm__("timer.320");
extern float GsWVMATRIX[4][4];
extern unsigned char *seVol[9];
extern void msSeAreaEnv(void),PauseSePointEnv(void),GetViewPos(Vec*),sceVu0ApplyMatrix(Vec*,float (*)[4],Vec*);
extern void msSeOnIdEnv(int,int,unsigned char,unsigned char,unsigned char);
extern unsigned int fptoui(float);
extern int CheckPosInBox(Point*,Vec*);
static __inline__ int PointVolume(unsigned char *volume,unsigned char *pan,Vec *position,unsigned int channel,int id,float angleScale,float maxDistance) {
 Vec view;float angle,bounded,ax,az,distance,factor;
 sceVu0ApplyMatrix(&view,GsWVMATRIX,position);
 angle=sdk_atan2_micro(view.x,view.z)*angleScale;
 bounded=angle < -3.1415927410125732f ? -3.1415927410125732f : angle > 3.1415927410125732f ? 3.1415927410125732f : angle;
 *pan=fptoui((bounded+3.1415927410125732f)*63.0f/3.1415927410125732f);
 ax=sdk_abs(view.x);az=sdk_abs(view.z);
 if(ax<az)distance=ax+az-ax*0.5f;
 else distance=ax+az-az*0.5f;
 if(distance>maxDistance)return 0;
 if(distance<500.0f)factor=1.0f;
 else factor=3000.0f/(distance+2500.0f);
 *volume=fptoui(seVol[channel][id]*factor);
 return 1;
}
void msSePointEnv(void) {
 Vec view;unsigned char volume,pan;int count=0,i;Point *point=pSobjHead;
 msSeAreaEnv();
 if(gGameMode&3){PauseSePointEnv();return;}
 if(env_timer++<6)return;
 env_timer=0;GetViewPos(&view);
 for(i=0;i<32;i++)count+=CheckEnv(1,i);
 for(;point;point=point->next){
  if(CheckPosInBox(point,&view)){
   if(!PointVolume(&volume,&pan,&point->position,5,(unsigned short)point->tone,1.0f,7500.0f)){volume=0;pan=64;}
   if(count<2&&!point->active){
    if(!CheckEnv(1,(unsigned char)point->channel)){
     msSeOnIdEnv(1,(unsigned short)point->tone,127,pan,(unsigned char)point->channel);
     ModifyEnv(1,volume,pan,(unsigned char)point->channel);
     point->active=1;env_timer=6;
    }
   }else if(CheckEnv(1,(unsigned char)point->channel))ModifyEnv(1,volume,pan,(unsigned char)point->channel);
  }else if(point->active){
   if(CheckEnv(1,(unsigned char)point->channel)){StopEnv(1,(unsigned char)point->channel);point->active=0;}
  }
 }
}
