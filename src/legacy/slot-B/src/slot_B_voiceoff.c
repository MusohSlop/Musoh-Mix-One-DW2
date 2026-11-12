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
void msVoiceOff(unsigned int channel,int note)
{
    if (g_fSeEnable) {
        unsigned char pitch=note+60;
        if (channel < 8) {
            unsigned int body=pitch|0x20000000;unsigned int bank=channel<<25;QueueSound(bank|body);
        }
        else kesSndHSynChNoteOff(1,8,0,pitch);
    }
}
