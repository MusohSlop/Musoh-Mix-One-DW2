extern int g_fSeEnable;
extern unsigned int uSndBatchCnt,uSndBatchBuf[];
extern void kesSndProcessBatch(int,unsigned int,void *);
static __inline__ void QueueSound(unsigned int word) {
 if(uSndBatchCnt>=127)kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);
 uSndBatchBuf[uSndBatchCnt++]=word;
}
static __inline__ unsigned int ModifyWord(unsigned int channel,unsigned int shared,unsigned char value,unsigned int operation) {unsigned int body=shared|value|operation;return channel|body;}
static __inline__ void ModifyId(unsigned int channel,unsigned char volume,unsigned char pan,unsigned char pitch,unsigned char id) {
 if(g_fSeEnable) {
  unsigned int bank=channel<<25;
  unsigned int shared=(pitch<<14)|(id<<7);
  QueueSound(ModifyWord(bank,shared,volume,0x50000000));
  QueueSound(ModifyWord(bank,shared,pan,0x60000000));
 }
}
void msSeModifyId(unsigned int channel,unsigned char volume,unsigned char pan,unsigned char pitch,unsigned char id) {ModifyId(channel,volume,pan,pitch,id);}
