extern int g_fSeEnable;
extern unsigned char portDef[9][3];
extern unsigned int uSndBatchCnt,uSndBatchBuf[];
extern void kesSndProcessBatch(int,unsigned int,void *);
static __inline__ void QueueSound(unsigned int word) {
 if(uSndBatchCnt>=127)kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);
 uSndBatchBuf[uSndBatchCnt++]=word;
}
static __inline__ unsigned int ProgramWord(unsigned int id,unsigned char volume,unsigned char pan) {
 unsigned int program=(id<<14)|pan;
 unsigned int level=(volume<<7)|0x70000000;
 return program|level|0x80000000;
}
static __inline__ unsigned int NoteWord(unsigned char volume,unsigned char pitch) {
 unsigned int body=(volume<<7)|pitch;
 return body|0x20000000;
}
void msVoiceOn(unsigned int channel,unsigned int id,int offset,unsigned char volume,unsigned char pan) {
 if(channel>=9)return;
 if(channel!=3&&id>=portDef[channel][2])return;
 if(g_fSeEnable) {
  unsigned char pitch=offset+60;
  unsigned int bank=channel<<25;
  QueueSound(bank|ProgramWord(id,volume,pan));
  QueueSound(bank|NoteWord(volume,pitch));
 }
}
