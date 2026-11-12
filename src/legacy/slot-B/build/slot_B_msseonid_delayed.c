extern int g_fSeEnable;
extern unsigned int uSndBatchCnt,uSndBatchBuf[];
extern void kesSndProcessBatch(int,unsigned int,void*);
static __inline__ void QueueSound(unsigned int word){if(uSndBatchCnt>=127)kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);uSndBatchBuf[uSndBatchCnt++]=word;}
static __inline__ unsigned int ProgramWord(unsigned int id,unsigned char volume,unsigned char pan){unsigned int program=(id<<14)|pan;unsigned int level=(volume<<7)|0x60000000;return program|level|0x80000000;}
static __inline__ unsigned int ModifyWord(unsigned int channel,unsigned int shared,unsigned char value,unsigned int operation){unsigned int body=shared|value|operation;return channel|body;}
void msSeOnId(unsigned int channel,unsigned int id,unsigned char volume,unsigned char pan,unsigned char pitch,unsigned char noteid){if(g_fSeEnable&&channel<8){unsigned int bank=channel<<25;unsigned int shared;QueueSound(bank|ProgramWord(id,volume,pan));shared=(pitch<<14)|(noteid<<7);QueueSound(ModifyWord(bank,shared,volume,0x40000000));QueueSound(ModifyWord(bank,shared,pan,0x60000000));QueueSound(ModifyWord(bank,shared,volume,0x50000000));}}
