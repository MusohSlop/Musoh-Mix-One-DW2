extern int g_fSeEnable;
extern unsigned int uSndBatchCnt,uSndBatchBuf[];
extern void kesSndProcessBatch(int,unsigned int,void *);
static __inline__ void QueueSound(unsigned int word) {
 if(uSndBatchCnt>=127)kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);
 uSndBatchBuf[uSndBatchCnt++]=word;
}
static __inline__ unsigned int MenuWord(unsigned int sound,unsigned char id) {unsigned int high=(sound<<14)|0x80000000;unsigned int low=(id<<7)|0x70000000;return high|low|0x40;}
void msSeOnMenu(unsigned int sound,unsigned char id) {
 if(g_fSeEnable) {
  QueueSound(MenuWord(sound,id));
  QueueSound((id<<7)|0x2000003c);
 }
}
