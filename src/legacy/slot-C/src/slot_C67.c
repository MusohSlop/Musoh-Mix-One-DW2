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
extern void kesSndHSynChProgram(int,int,int,unsigned char),kesSndHSynChVolume(int,int,int,unsigned char),kesSndHSynChNoteOn(int,int,int,unsigned char,unsigned char);
void msSeOn(unsigned int channel,unsigned int id,unsigned char volume,unsigned char pan,unsigned char pitch) {
 if(channel>=9)return;
 if(id>=portDef[channel][2])return;
 if(g_fSeEnable) {
  if(channel<8) {
   unsigned int bank=channel<<25;
   QueueSound(bank|ProgramWord(id,volume,pan));
   QueueSound(bank|NoteWord(volume,pitch));
  } else {
   kesSndHSynChProgram(1,channel,0,id);
   kesSndHSynChVolume(1,channel,0,volume);
   kesSndHSynChNoteOn(1,channel,0,60,volume);
  }
 }
}
