extern int g_fSeEnable;
extern unsigned int uSndBatchCnt, uSndBatchBuf[];
extern int kesSndProcessBatch(int, unsigned int, void *);
static __inline__ void QueueSound(unsigned int word)
{
    if (uSndBatchCnt >= 127)
        kesSndProcessBatch(1, uSndBatchCnt, uSndBatchBuf);
    uSndBatchBuf[uSndBatchCnt++] = word;
}
void msSeOffId(unsigned int channel, unsigned char id)
{
    if (!g_fSeEnable || channel >= 8) return;
    {
        unsigned int body = (id << 7) | 0x400f0000;
        unsigned int bank = channel << 25;
        QueueSound(bank | body);
    }
}
