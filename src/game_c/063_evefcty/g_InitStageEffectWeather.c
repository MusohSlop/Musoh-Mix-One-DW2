#include "ee_macros.h"
typedef unsigned long long u64;
typedef unsigned int Quad632 __attribute__((mode(TI)));
typedef union Vector632 {Quad632 bits;float value[4];} Vector632;
struct Sheet632 {char prefix[0x1fe];unsigned short kind,state,alpha;char gap[0x254-0x204];float fog0,fog1;char gap2[4];void (*update)(void),(*draw)(void);};
struct ThunderPacket632 {char prefix[16];u64 tag[2],blend,blendreg,test,testreg,color,colorreg,clamp,clampreg;};
extern struct Sheet632 *_psSheetObj;
extern unsigned int _unDispFlag[64];
extern unsigned char _byStgEfctSEID,_byStgEfctWindMode,_byStgEfctFireMode;
extern struct ThunderPacket632 _sThunderAlpha;
extern struct {char prefix[0x204];int active,timer;} _sThunderInfo;
extern u64 aREGSET_TAG[2],SNOW_TEX;
extern void GetViewPos(Vector632*),UnlinkList(struct Sheet632*),set_sheet_obj(struct Sheet632*,Vector632*,u64,int,float,float),get_fog_param(float*,float*),SetAllStgEfctObj(void),DrawAllStgEfctObj(void);
extern struct Sheet632*getList(int);
void g_InitStageEffectWeather(void){
 Vector632 view,position;struct Sheet632 *sheet;int i;
 _psSheetObj=0;GetViewPos(&view);
 if(_psSheetObj){if(_psSheetObj->state)goto common;UnlinkList(_psSheetObj);}
 sheet=getList(0);_psSheetObj=sheet;
 if(sheet){
  ee_copy16(&position,&view);
  set_sheet_obj(sheet,&position,SNOW_TEX,128,1.0f,1.0f);
  sheet->kind=0;sheet->state=0;get_fog_param(&sheet->fog0,&sheet->fog1);
  sheet->update=SetAllStgEfctObj;sheet->draw=DrawAllStgEfctObj;sheet->alpha=255;
 }
 common:
 for(i=63;i>=0;i--)_unDispFlag[i]=0;
 _sThunderAlpha.tag[0]=aREGSET_TAG[0];_sThunderAlpha.tag[1]=aREGSET_TAG[1];
 _sThunderAlpha.blend=0x8000000026ULL;_sThunderAlpha.blendreg=0x43;
 _sThunderAlpha.test=0;_sThunderAlpha.testreg=0x49;
 _sThunderAlpha.color=0x8000008080ULL;_sThunderAlpha.colorreg=0x3b;
 _sThunderAlpha.clamp=0;_sThunderAlpha.clampreg=0x4b;
 _byStgEfctSEID=255;_byStgEfctWindMode=0;_byStgEfctFireMode=0;
 _sThunderInfo.active=0;_sThunderInfo.timer=0;
}
