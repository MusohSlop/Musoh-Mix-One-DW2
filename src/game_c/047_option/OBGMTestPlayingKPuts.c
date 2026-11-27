#define OC_REGION_ONLY
#include "047_option.h"
#if DW2_REGION >= DW2_REGION_EU
#define OC_PLAY_Y 348   /* "Playing" lines (PAL screen) */
#else
#define OC_PLAY_Y 304
#endif
extern struct {char pad[OC_OFS(0x38db0)];int track,other,text[3];} *ocp;
extern char bgmtest_title[19][OC_BGM_TITLE];
extern const char *bgmplay_msg[19];
extern void KWindowSize(int,int),KWindowMCol(int),KWindowSetCentering(int),KWindowMojiSize(OC_MOJI_PARAMS),KPutsPlconClear(int),KWindowFCol(int),KWindowPos(int,int),KPutsCaution(int,int);
extern int KPuts(const char*),KPrintf(char*,const char*,...);
extern void KPutsPlAnimeSet2(int,int,int,int,int,int,int,int,int);
void OBGMTestPlayingKPuts(int enabled)
{
 char text[OC_BGM_TEXT];unsigned int i;
 if(enabled) {
  KWindowSize(640,20);KWindowMCol(15);KWindowSetCentering(1);OC_MOJI_SIZE(11, 20);
  if(ocp->text[0])KPutsPlconClear(ocp->text[0]);
  KWindowFCol(15);KWindowPos(0,OC_PLAY_Y);
#if DW2_REGION == DW2_REGION_FR
  KPrintf(text,"Th\263me musical de %s",bgmtest_title[ocp->track]);
#elif DW2_REGION == DW2_REGION_DE
  KPrintf(text,"Erkennungsmelodie f|r %s",bgmtest_title[ocp->track]);
#elif DW2_REGION >= DW2_REGION_US
  KPrintf(text,"Theme song for %s",bgmtest_title[ocp->track]);
#else
  KPrintf(text,"%s\202\314\203\145\201\133\203\175\213\310",bgmtest_title[ocp->track]);
#endif
  ocp->text[0]=KPuts(text);
  KPutsPlAnimeSet2(ocp->text[0],13,480,120,240,360,0,0,0);
  if(ocp->text[1])KPutsPlconClear(ocp->text[1]);
  KWindowFCol(1);KWindowPos(0,OC_PLAY_Y+24);
  ocp->text[1]=KPuts(bgmplay_msg[ocp->track]);
  KPutsCaution(ocp->text[1],1);
  if(ocp->text[2])KPutsPlconClear(ocp->text[2]);
  KWindowFCol(6);KWindowPos(0,OC_PLAY_Y+48);
#if DW2_REGION == DW2_REGION_FR
  ocp->text[2]=KPuts("Lecture");
#elif DW2_REGION == DW2_REGION_DE
  ocp->text[2]=KPuts("Spielen");
#elif DW2_REGION >= DW2_REGION_US
  ocp->text[2]=KPuts("Playing");
#else
  ocp->text[2]=KPuts("\202\157\202\153\202\140\202\170\222\206");
#endif
  KPutsPlAnimeSet2(ocp->text[2],13,480,120,240,360,240,0,0);
 }else {
  for(i=0;i<3;i++)if(ocp->text[i]!=OC_NO_TEXT){KPutsPlconClear(ocp->text[i]);ocp->text[i]=OC_NO_TEXT;}
 }
}
