#include "254_videodec.h"

/* VoBuf element layouts as decBs0 indexes them (vobuf.c keeps them opaque) */
typedef struct { unsigned int v[640 * 480]; } VoFrame;                   /* 0x12c000 */
typedef struct { int status; int pad[15]; unsigned char v[2][0x1a500]; } VoFrameTag; /* 0x34a40 */

extern volatile int iPlayMovIsCountVblank;
extern volatile int iPlayMovDisplayPage;
extern volatile int iPlayMovIsSwitchWait;
extern int sceMpegIsEnd(sceMpeg *);
extern int sceMpegGetPicture(sceMpeg *, void *, int);
extern int sceMpegReset(sceMpeg *);
extern int kpmVideoDecGetState(VideoDec *);
extern void *kpmVoBufGetData(VoBuf *);
extern void kpmVoBufIncCount(VoBuf *);
extern void kpmVoBufDecCount(VoBuf *);
extern void kpmSwitchThread(void);
extern void kpmCdStrWait(int);
extern int sceGsSyncPath(int, int);
extern void kpmDispSetTags(void *, void *, void *, int, int, int, int, int, int, int);
extern void kpmDispLoadImage(void *);

int decBs0(VideoDec *vd)
{
    sceMpeg *mp;
    void *voData;
    int status = 1;
    int i;

    mp = &vd->mpeg;
    while (!sceMpegIsEnd(&vd->mpeg)) {
        if (kpmVideoDecGetState(vd) == 1) {
            status = -1;
            break;
        }
        while (!(voData = kpmVoBufGetData(&pPlayMovWork->voBuf)))
            kpmSwitchThread();
        if (sceMpegGetPicture(mp, voData, 1200) < 0) {
            kpmVideoDecAbort(&pPlayMovWork->videoDec);
            pPlayMovWork->error = -1;
        } else {
            if (mp->frameCount == 0) {
                for (i = 0; i < pPlayMovWork->voBuf.size; i++) {
                    kpmDispSetTags(pPlayMovWork->dbuff, ((VoFrameTag *)pPlayMovWork->voBuf.tag)[i].v[0],
                                   &((VoFrame *)pPlayMovWork->voBuf.data)[i], 0, 0, 0, 640, 448, mp->width, mp->height);
                    kpmDispSetTags(pPlayMovWork->dbuff, ((VoFrameTag *)pPlayMovWork->voBuf.tag)[i].v[1],
                                   &((VoFrame *)pPlayMovWork->voBuf.data)[i], 1, 0, 0, 640, 448, mp->width, mp->height);
                }
            }
            if (mp->frameCount >= 0) {
                if (mp->frameCount == 0)
                    kpmCdStrWait(32);
                kpmVoBufIncCount(&pPlayMovWork->voBuf);
                if (iPlayMovIsSwitchWait) {
                    while (!iPlayMovIsCountVblank)
                        kpmSwitchThread();
                    while (iPlayMovIsSwitchWait)
                        ;
                }
                sceGsSyncPath(0, 0);
                kpmDispLoadImage(((VoFrameTag *)pPlayMovWork->voBuf.tag)->v[iPlayMovDisplayPage]);
                if (pPlayMovWork->abortArg)
                    ((void (*)(int))pPlayMovWork->abortArg)(mp->frameCount);
                sceGsSyncPath(0, 0);
                iPlayMovIsSwitchWait = 1;
                ((VoFrameTag *)pPlayMovWork->voBuf.tag)->status = 0;
                kpmVoBufDecCount(&pPlayMovWork->voBuf);
            }
        }
        kpmSwitchThread();
    }
    sceMpegReset(mp);
    return status;
}
