extern int g_fSeEnable;
extern unsigned int uSndBatchCnt;
extern unsigned int uSndBatchBuf[];
extern int kesSndProcessBatch(int,unsigned int,void*);
extern void kesSndHSynChNoteOff(int,int,int,unsigned char);
extern void kesSndHSynChVolume(int,int,int,unsigned char);
extern void kesSndHSynSetVolume(int,int,int);
extern void LoadBankData(int,int);
static __inline__ void QueueSound(unsigned int word)
{
    if (uSndBatchCnt >= 127) kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);
    uSndBatchBuf[uSndBatchCnt++] = word;
}
void msSeSetVolume(int volume)
{
    if (g_fSeEnable) {
        unsigned char channel;
        kesSndHSynChVolume(1,8,0,volume);
        kesSndHSynSetVolume(1,8,volume);
        {unsigned int body=volume|0x11000000;
        for (channel=0;channel<8;channel++){unsigned int bank=channel<<25;QueueSound(bank|body);}}
    }
}
