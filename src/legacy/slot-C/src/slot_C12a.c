extern struct {
    int state,pending,field08,command,result;
    unsigned char gap[0x14];
    volatile int handle;
    unsigned char gap2[0x30];
    void *volatile work;
    unsigned char tail[0x38];
} Mc2Data;
extern void *musou_loadp;
extern void free(void *);
extern int sceMcClose(int);
extern int sceMcSync(int,int *,int *);
typedef struct {
    unsigned char prefix[0x1100];
    int state,field04,field08,result,pending,timer;
    unsigned char gap[0x100];
    int first,second,field1220;
} InputYesNo;
extern InputYesNo *iyncp;
extern void KPutsPlconClear(int);
extern int g_fMonoral,g_iBgmVolume;
extern struct { unsigned int flags; int number,loop,volume; } gBgmReq;
extern void koeiAdsSetVolume(int,int);
extern void kesSndHSynSetOutputMode(int,int);
extern struct {
    unsigned char prefix[0x60];
    int monoral,bgm,se;
    unsigned char pad[0x1574];
    int display_x,display_y;
    unsigned char rest[0x9b8];
} gstatus;
extern void kSndWrapSetOutputMode(int);
extern int Kajyuu(int,int,int,int);
extern int kSndWrapBGMvolume(int);
extern void msSeSetVolume(int);
extern void SetDisplayPosition(int,int);

void OptionDataPreparation(void)
{
    kSndWrapSetOutputMode(gstatus.monoral);
    kSndWrapBGMvolume(Kajyuu(8191,gstatus.bgm&15,0,15-(gstatus.bgm&15)));
    msSeSetVolume(Kajyuu(16383,gstatus.se&15,0,15-(gstatus.se&15)));
    SetDisplayPosition(gstatus.display_x,gstatus.display_y);
}
