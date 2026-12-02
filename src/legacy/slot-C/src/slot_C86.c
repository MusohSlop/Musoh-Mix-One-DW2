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
static __inline__ void SeOn(unsigned int channel,unsigned int id,unsigned char volume,unsigned char pan,unsigned char pitch) {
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

extern int rand(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int CalcVolPan(unsigned char *,unsigned char *,float *,unsigned int,int,float,float);   /* as defined (sdk-assisted C363) */
#define CalcVolPan(a,b,v,p,pos,ch,id) (CalcVolPan)(v,p,pos,ch,id,a,b)
#else
extern int CalcVolPan(float,float,unsigned char *,unsigned char *,float *,unsigned int,int);
#endif
void msSeOn3D(unsigned int channel,unsigned int id,unsigned char pitch,float *position)
{
 unsigned char volume,pan;
 unsigned char adjusted;
 if(channel==3) {
  adjusted=pitch;
  if(id<10) {
   adjusted=rand()%8;
   adjusted=adjusted<4?adjusted:adjusted+1;
   adjusted=pitch+(unsigned char)(adjusted-4);
  }
 } else adjusted=pitch;
 if(CalcVolPan(6.0f,4000.0f,&volume,&pan,position,channel,id))
  SeOn(channel,id,volume,pan,adjusted);
}
