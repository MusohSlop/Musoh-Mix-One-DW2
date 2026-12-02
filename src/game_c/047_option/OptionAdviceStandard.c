#define OC_REGION_ONLY
#include "047_option.h"
extern struct {
    unsigned char prefix[0x12e28];
    unsigned int first;
    unsigned char pad[0x10];
    unsigned int limit;
    unsigned char gap[0x2c50];
    unsigned int tbf[0];
} kc;
extern int msSeIdTable[3];
extern void msSeOnId(int,int,unsigned char,unsigned char,unsigned char,unsigned char);
extern unsigned char *ocp;
extern void KPutsStandard(void);
extern void KWindowPos(int,int);
extern int bInViewVolume(void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *SetDispModelWeapon(void *,int,int);   /* as defined */
#define SetDispModelWeapon(m, a, b) (SetDispModelWeapon)(m, (unsigned char)(a), (unsigned char)(b))   /* the caller passes bytes */
#else
extern void SetDispModelWeapon(void *,unsigned char,unsigned char);
#endif
extern unsigned int uSndBatchCnt;
extern unsigned char uSndBatchBuf[];
extern int kesSndGetRemoteStatus(void);
extern void kesSndProcessBatch(int,unsigned int,void *);
extern void FlushBgmReq(int);
extern void msFadingVolume(void);

unsigned int KPutsTbfSpace(void)
{
    unsigned int i;
    for (i = kc.first; i < kc.limit; i++)
        if (!kc.tbf[i]) return i;
    return 0;
}
void msSeOnIdEnv(int index,int id,unsigned char volume,unsigned char pan,
                 unsigned char channel)
{
    if (channel < 32) {
        if (!((msSeIdTable[index] >> channel) & 1)) {
            msSeIdTable[index] |= 1 << channel;
            msSeOnId(5,id,volume,pan,60,index*32+channel);
        }
    }
}
void OptionAdviceStandard(void)
{
    KPutsStandard();
#if DW2_PLATFORM == DW2_PLATFORM_PC
    /* the sixth page is GRAPHICS in the PC build (port/include/pc_option_rows.h), a page like the others */
    KWindowPos(OC_ADVICE_X,OC_ADVICE_Y);
#else
    if (*(int *)(ocp+OC_OFS(0x38d7c)) == 6) KWindowPos(OC_ADVICE_X,OC_ADVICE_Y6);
    else KWindowPos(OC_ADVICE_X,OC_ADVICE_Y);
#endif
}
void draw_evrob(unsigned char *object)
{
    unsigned char *weapon = object + 0x260;
    unsigned char *model = object + 16;
    if (!model[0x1e0] && bInViewVolume(object + 0x1b0))
        SetDispModelWeapon(model,weapon[16],weapon[17]);
}
void FlushSndReq(int wait)
{
    if (uSndBatchCnt) {
        if (wait || kesSndGetRemoteStatus() != -1) {
            kesSndProcessBatch(wait,uSndBatchCnt,uSndBatchBuf);
            uSndBatchCnt = 0;
        }
    }
}
void kSndWrapFlush(int wait)
{
    if (uSndBatchCnt) {
        if (wait || kesSndGetRemoteStatus() != -1) {
            kesSndProcessBatch(wait,uSndBatchCnt,uSndBatchBuf);
            uSndBatchCnt = 0;
        }
    }
    FlushBgmReq(wait);
    msFadingVolume();
}
