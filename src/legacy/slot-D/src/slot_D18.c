#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
struct FaceSector18 {int sector, length; int other[2];};
extern struct FaceSector18 face_mot_sec[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *sec_read(int,int);   /* PC (64-bit): it returns the buffer, a pointer */
#else
extern int sec_read(int,int);
#endif
extern int SetSectorReadList(int,int,void *);
void ReadFaceMotion(int index){sec_read(face_mot_sec[index].sector,face_mot_sec[index].length);}
void ReadFaceMotionNB(int index,void *buffer){SetSectorReadList(face_mot_sec[index].sector,face_mot_sec[index].length,buffer);}
extern void SMES_InitStage(void),SMES_DrawStage(void),NowLoading(void);
extern void fade_start(int,int,int),set_user_callback(void (*)(void));
extern int gNLcnt;
extern void (*NowLoadDispFunc)(void);
void NowLoadingStartStage(void){SMES_InitStage();gNLcnt=0;fade_start(16,0,0);NowLoadDispFunc=SMES_DrawStage;set_user_callback(NowLoading);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Gob18 {void *x;struct Gob18 *next;void *dw2_p8;unsigned char pad[16];unsigned flags;};   /* PC (64-bit): a Gobject, attr at 0x28 */
#else
struct Gob18 {int x;struct Gob18 *next;unsigned char pad[20];unsigned flags;};
#endif
extern struct Gob18 *pGobjHead,*pGob_tr,*pGob_tr_tmp;
void init_stage_transparent_gobp(void){struct Gob18 *p=pGobjHead;pGob_tr=0;pGob_tr_tmp=p;while(p){if(p->flags&0x4000){pGob_tr=p;break;}p=p->next;}}
extern void sceVif1PkRef(void *,void *,int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void g_draw_briefing_back(void *a,void*b){d2s_ref_gour(a,b);}   /* (the background as the renderer's draws) */
#else
void g_draw_briefing_back(void *a,void*b){sceVif1PkRef(a,b,7,0,0,0);}
#endif
struct Thunder18 {unsigned char pad[0x204];int a,b;};
extern struct Thunder18 _sThunderInfo;
extern void *_psSheetObj;
extern unsigned char _byStgEfctSEID,_byStgEfctWindMode,_byStgEfctFireMode;
extern void UnlinkList(void *);
void g_EndStageEffectWeather(void){if(_psSheetObj)UnlinkList(_psSheetObj);_byStgEfctSEID=255;_sThunderInfo.b=0;_sThunderInfo.a=0;_byStgEfctWindMode=0;_byStgEfctFireMode=0;_psSheetObj=0;}
