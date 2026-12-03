#include "ee_macros.h"
typedef unsigned long long u64;
typedef unsigned int Quad632 __attribute__((mode(TI)));
typedef union Vector632 {Quad632 bits;float value[4];} Vector632;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a sheet-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned at
   0x20, the callbacks at 0x270/0x278 on x86-64 */
struct Sheet632 {char prefix[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_prefix10[0x1ee];unsigned short kind,state,alpha;char gap[0x254-0x204];float fog0,fog1;char gap2[4];void (*update)(struct Sheet632 *);void (*draw)(struct Sheet632 *,int);};
#else
struct Sheet632 {char prefix[0x1fe];unsigned short kind,state,alpha;char gap[0x254-0x204];float fog0,fog1;char gap2[4];void (*update)(struct Sheet632 *);void (*draw)(struct Sheet632 *,int);};
#endif
struct ThunderAD632 {u64 data,reg;};
struct ThunderPacket632 {char prefix[16];u64 tag[2];struct ThunderAD632 ad[4];};
extern struct Sheet632 *_psSheetObj;
extern unsigned int _unDispFlag[64];
extern unsigned char _byStgEfctSEID,_byStgEfctWindMode,_byStgEfctFireMode;
extern struct ThunderPacket632 _sThunderAlpha;
extern struct {char prefix[0x204];int active,timer;} _sThunderInfo;
extern u64 aREGSET_TAG[2],SNOW_TEX;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void GetViewPos(Vector632*),UnlinkList(struct Sheet632*),set_sheet_obj(struct Sheet632*,const Vector632*,u64,unsigned short,float,float),get_fog_param(float*,float*),SetAllStgEfctObj(struct Sheet632*),DrawAllStgEfctObj(struct Sheet632*,int);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void GetViewPos(Vector632*),UnlinkList(struct Sheet632*),set_sheet_obj(struct Sheet632*,const Vector632*,float,float,u64,unsigned short),get_fog_param(float*,float*),SetAllStgEfctObj(struct Sheet632*),DrawAllStgEfctObj(struct Sheet632*,int);
#endif
extern struct Sheet632*getList(int);
void g_InitStageEffectWeather(void){
 Vector632 view,position;
 struct Sheet632 *sheet;
 int i;
 Vector632 *pv;
 struct ThunderAD632 *ad;
 u64 reg43;
 _psSheetObj=0;
 GetViewPos(&view);
 pv=&view;
 if(_psSheetObj){if(_psSheetObj->state)goto common;UnlinkList(_psSheetObj);}
 sheet=getList(0);
 _psSheetObj=sheet;
 if(sheet){
  ee_copy16(&position,pv);
  set_sheet_obj(sheet,&position,1.0f,1.0f,SNOW_TEX,128);
  sheet->kind=0;
  sheet->state=0;
  get_fog_param(&sheet->fog0,&sheet->fog1);
  sheet->alpha=255;
  sheet->update=SetAllStgEfctObj;
  sheet->draw=DrawAllStgEfctObj;
 }
 common:
 for(i=0;i<64;i++)_unDispFlag[i]=0;
 reg43=0x43;
 _sThunderAlpha.ad[0].data=0x8000000026ULL;
 _byStgEfctSEID=255;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
 _sThunderAlpha.tag[0]=aREGSET_TAG[0];
#endif
 _byStgEfctWindMode=0;
 _byStgEfctFireMode=0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
 _sThunderAlpha.tag[1]=aREGSET_TAG[1];
#endif
 ad=_sThunderAlpha.ad;
 _sThunderInfo.active=0;
 _sThunderInfo.timer=0;
 ad[1].data=0;
 ad[0].reg=reg43;
 ad[1].reg=0x49;
 ad[2].reg=0x3b;
 ad[2].data=0x8000008080ULL;
 ad[3].reg=0x4b;
 ad[3].data=0;
}
