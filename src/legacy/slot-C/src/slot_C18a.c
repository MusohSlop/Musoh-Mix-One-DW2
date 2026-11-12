extern int g_fSeEnable;
extern unsigned int uSndBatchCnt;
extern unsigned int uSndBatchBuf[];
extern void kesSndProcessBatch(int,unsigned int,void*);
extern void kesSndHSynChNoteOff(int,int,int,unsigned char);
extern void kesSndHSynChVolume(int,int,int,unsigned char);
extern void kesSndHSynSetVolume(int,int,int);
extern void LoadBankData(int,int);
static __inline__ void QueueSound(unsigned int word)
{
    if (uSndBatchCnt >= 127) kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);
    uSndBatchBuf[uSndBatchCnt++] = word;
}
void msSeOff(unsigned int channel)
{
    if (g_fSeEnable) {
        if (channel < 8) QueueSound((channel<<25) | 0x2000003c);
        else kesSndHSynChNoteOff(1,8,0,60);
    }
}
