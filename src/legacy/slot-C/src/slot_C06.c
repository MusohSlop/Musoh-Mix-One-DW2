extern void msSeOnId(int,int,unsigned char,unsigned char,unsigned char,unsigned char);
extern int fadeBgmFlag, fadeBgmNo, fadeBgmLoop, fadeBgmVol;
extern int g_iBgmVolume, g_fBgmEnable;
extern int NowBgmVolumGet(void);
extern int kesSndHSynGetChStat(int,int,unsigned char *);
extern int msSeIdTable[3];
extern struct { unsigned int flags; int number; int loop; int volume; } gBgmReq;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_situation_minimap(int,void*);
#else
extern void set_situation_minimap(int,int);
#endif
extern unsigned char group_info[40800];
extern void start_event(int,void *,int);
extern void *pgItemModelData;
extern void free(void *);
extern void *musou_loadp;
extern void *memalign(unsigned int,unsigned int);
extern void sceMcInit(void);
extern void Mc2InitData(void);

void msSeOnIdEvent(int type,int id,unsigned char volume,unsigned char pan,
                   unsigned char pitch,unsigned char channel)
{
    if (channel < 32)
        msSeOnId(type,id,volume,pan,pitch,channel+64);
}
void msSetBgmFading(int number,int loop)
{
    if (!fadeBgmFlag) {
        fadeBgmNo = number;
        fadeBgmFlag = 1;
        fadeBgmLoop = loop;
        if (loop != -1 && NowBgmVolumGet()) fadeBgmVol = 8191;
        else fadeBgmVol = g_iBgmVolume;
    }
}
int msGetChStat(int channel)
{
    unsigned char status[16];
    int result = kesSndHSynGetChStat(1,channel,status);
    if (result == 0) return status[0];
    return result;
}
int kSndWrapBGMplay(unsigned int number,int loop)
{
    if (number >= 19) return -1;
    if (g_fBgmEnable) {
        gBgmReq.number = number;
        gBgmReq.loop = loop;
        gBgmReq.flags = (gBgmReq.flags & ~0x36) | 1;
    }
    return 0;
}
void start_scienario_set(void)
{
    set_situation_minimap(0,0);
    start_event(5,group_info,2);
}
void ReleaseItem(void)
{
    if (pgItemModelData) free(pgItemModelData);
    pgItemModelData = 0;
}
void McInit(void)
{
    sceMcInit();
    Mc2InitData();
    musou_loadp = memalign(64,8096);
}
