#define OC_REGION_ONLY
#include "047_option.h"
#if DW2_REGION == DW2_REGION_FR
#define SA_TEXT1 "La luminosit\262 est optimale lorsque l'\262chelle des gris \261 gauche"
#define SA_TEXT2 "du centre de l'\262cran est visible"
#elif DW2_REGION == DW2_REGION_DE
#define SA_TEXT1 "Die Helligkeitseinstellung ist ideal, wenn die Graustufenkala"
#define SA_TEXT2 "links neben der Bildschirmmitte sichtbar ist."
#else
#define SA_TEXT1 "Brightness is at its best when the gray scale to the left"
#define SA_TEXT2 "of screen center can be seen."
#endif
#if DW2_REGION == DW2_REGION_FR
#define SA_TITLE_X 164   /* FR: title moves to x 164 */
#elif DW2_REGION == DW2_REGION_DE
#define SA_TITLE_X 200
#else
#define SA_TITLE_X 112
#endif
struct Message171{int active,style,packet,fade[10],move[10];struct Message171*next;};
struct List171{int flags;struct Message171*head;};
struct Option171{char p0[OC_OFS(0x38d70)];int ended;unsigned ticks;int value78,value7c,value80,value84,value88;char p1[OC_OFS(0x38e9c + OC_GROW)-OC_OFS(0x38d8c)];int text1,text2,seat;char p2[OC_OFS(0x38ee8 + OC_GROW)-OC_OFS(0x38ea8 + OC_GROW)];int abort;struct List171 list[OC_LISTS];};
struct Command171{int unused,id,arg,y,xpos,ypos;unsigned short type,special;};
struct Menu171{struct Command171 title,row[8][8];};
struct Image171{int type,blend,unused,x,y,w,h,tail[4];};
extern struct Option171*ocp;extern struct Menu171 ost[8];extern struct Image171 oid[96];
extern struct{char p[0x1e1c];int unlocked,opening;}gstatus;
extern int g_bSoftReset,wait_vsync(void),kSndWrapFlush(int),KPuts(const char*),KPutsSeatXYWHT(int,int,int,int,int);
extern void OptionCsr1Put(int,int),OptionCsr23Put(int,int),OptionAdviceOnOff(int,int,int),OptionAnimeBackElastic(int),OptionAnimeCommandMsg(int),OptionVifTrans(int),KPutsVifTrans(void),OptionSetAnimeCommandFade(int,int,int,int),OCommandMsgSetAnime(int,int,int,int,int,int,int);
extern void KPutsStandard(void),KWindowSize(int,int),KWindowPos(int,int),KWindowSetCentering(int),KWindowMojiSize(OC_MOJI_PARAMS),KWindowBCol(int);
static inline int Abort171(void){if(g_bSoftReset)ocp->abort=1;else if(!ocp->abort)goto z;return 1;z:return 0;}
static inline void Enable171(int id,int on){if(id>=OC_LISTS)return;if(!gstatus.opening&&id==104){ocp->list[id].flags=0;return;}if(!gstatus.unlocked&&(id==14||id==126)){ocp->list[id].flags=0;return;}ocp->list[id].flags=on;}
static inline struct Command171*GetCommand171(struct Menu171*menu,int row){return &menu->row[row][0];}
#if DW2_REGION >= DW2_REGION_EU
#define SA_TITLE_Y 240   /* PAL screen */
#define SA_Y       292
#define SA_Y2      324
#else
#define SA_TITLE_Y 220
#define SA_Y       256
#define SA_Y2      288
#endif
void OptionScreenAdjustInit(int frame){
 int i,first;struct Command171*title;
#if DW2_REGION >= DW2_REGION_EU
 ocp->text2=OC_NO_TEXT;ocp->text1=OC_NO_TEXT;ocp->seat=4;
#else
 ocp->seat=4;ocp->text2=OC_NO_TEXT;ocp->text1=OC_NO_TEXT;
#endif
 OptionCsr1Put(frame,0);OptionCsr23Put(frame,0);OptionAdviceOnOff(frame,0,65535);
 title=GetCommand171(ost,5);OptionSetAnimeCommandFade(frame,1,0,title->id+97);OCommandMsgSetAnime(frame,title->id+97,4,48,SA_TITLE_Y,SA_TITLE_X,48);Enable171(title->id+97,1);
 first=0;while(ocp->list[title->id+97].head->move[0]){
  if(first){frame=wait_vsync();if(Abort171())break;}else first=1;
  OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);
 }
 ocp->value88=ocp->value84;ocp->value84=0;ocp->value78=ocp->value80;ocp->value7c=ocp->value80;
 for(i=15;i<39;i++){ocp->list[i].flags=1;OCommandMsgSetAnime(frame,i,2,65535,0,0,0);}
 for(i=39;i<44;i++){ocp->list[i].flags=1;OCommandMsgSetAnime(frame,i,5,oid[i].x+640,oid[i].y,oid[i].x,oid[i].y);}
#if DW2_REGION >= DW2_REGION_US
 KPutsStandard();KWindowSize(640,32);KWindowPos(0,SA_Y);KWindowSetCentering(1);KWindowMojiSize(12,28);
 ocp->text1=KPuts(SA_TEXT1);KWindowPos(0,SA_Y2);ocp->text2=KPuts(SA_TEXT2);KWindowBCol(1);ocp->seat=KPutsSeatXYWHT(0,SA_Y,640,64,0);
#else
 KPutsStandard();KWindowSize(640,32);KWindowPos(0,256);KWindowSetCentering(1);KWindowMojiSize(22);
 ocp->text1=KPuts("\x83\x65\x83\x8c\x83\x72\x82\xcc\x96\xbe\x82\xe9\x82\xb3\x92\xb2\x90\xdf\x82\xc5\x81\x41\x89\xe6\x96\xca\x92\x86\x89\x9b\x82\xe6\x82\xe8\x89\x45\x91\xa4\x82\xcc\x83\x4f\x83\x8c\x81\x5b\x83\x58\x83\x50\x81\x5b\x83\x8b\x82\xaa");KWindowPos(0,288);ocp->text2=KPuts("\x8c\xa9\x82\xa6\x82\xe9\x82\xe6\x82\xa4\x82\xc9\x82\xc8\x82\xea\x82\xce\x81\x41\x82\xb1\x82\xcc\x83\x51\x81\x5b\x83\x80\x82\xc9\x8d\xc5\x93\x4b\x82\xc8\x96\xbe\x82\xe9\x82\xb3\x82\xc5\x82\xb7\x81\x42");KWindowBCol(1);ocp->seat=KPutsSeatXYWHT(0,256,640,64,0);
#endif
 while(ocp->list[39].head->move[0]){frame=wait_vsync();if(Abort171())break;OptionAnimeBackElastic(frame);OptionAnimeCommandMsg(frame);ocp->ticks++;OptionVifTrans(frame);KPutsVifTrans();kSndWrapFlush(1);}
}
