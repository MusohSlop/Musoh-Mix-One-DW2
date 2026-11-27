#include "254_videodec.h"

/* Europe (PAL) decodes 640x512 (1280 macroblocks), tag pages of 0x1e100 and shows 512 lines;
   Japan and the US decode 640x480 (1200 macroblocks), tag pages of 0x1a500 and show 448. */
#if DW2_REGION >= DW2_REGION_EU
#define VO_FRAME_H 512
#define VO_DISP_H 512
#define VO_MBS 1280
#define VO_TAG_PAGE 0x1e100
#else
#define VO_FRAME_H 480
#define VO_DISP_H 448
#define VO_MBS 1200
#define VO_TAG_PAGE 0x1a500
#endif

/* VoBuf element layouts as decBs0 indexes them (vobuf.c keeps them opaque) */
typedef struct { unsigned int v[640 * VO_FRAME_H]; } VoFrame;       /* 0x12c000 (Europe 0x140000) */
typedef struct { int status; int pad[15]; unsigned char v[2][VO_TAG_PAGE]; } VoFrameTag; /* 0x34a40 (Europe 0x3c240) */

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
        if (sceMpegGetPicture(mp, voData, VO_MBS) < 0) {
            kpmVideoDecAbort(&pPlayMovWork->videoDec);
            pPlayMovWork->error = -1;
        } else {
            if (mp->frameCount == 0) {
                for (i = 0; i < pPlayMovWork->voBuf.size; i++) {
                    kpmDispSetTags(pPlayMovWork->dbuff, ((VoFrameTag *)pPlayMovWork->voBuf.tag)[i].v[0],
                                   &((VoFrame *)pPlayMovWork->voBuf.data)[i], 0, 0, 0, 640, VO_DISP_H, mp->width, mp->height);
                    kpmDispSetTags(pPlayMovWork->dbuff, ((VoFrameTag *)pPlayMovWork->voBuf.tag)[i].v[1],
                                   &((VoFrame *)pPlayMovWork->voBuf.data)[i], 1, 0, 0, 640, VO_DISP_H, mp->width, mp->height);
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
