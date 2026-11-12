extern int g_fSeEnable;
extern unsigned int uSndBatchCnt,uSndBatchBuf[];
extern void kesSndProcessBatch(int,unsigned int,void *);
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
   msSeIdTable[index]&=~(1<<id);
   StopId(5,index*32+id);
  }
 }
}
static __inline__ int CheckEnv(int index,unsigned char id) {
 int result=0;
 if(id<32)if((msSeIdTable[index]>>id)&1)result=1;
 return result;
}
struct Point69 {int unknown;struct Point69 *next;int unknown8;unsigned short state;unsigned char id,pad;};
extern struct Point69 *pSobjHead;
void PauseSePointEnv(void) {
 struct Point69 *point=pSobjHead;
 while(point) {
  if(CheckEnv(1,point->id)) {StopEnv(1,point->id);point->state=0;}
  point=point->next;
 }
}
