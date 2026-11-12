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
void msSeOffIdEvent(unsigned int channel,unsigned char id) {
 if(id<32)StopId(channel,id+64);
}
