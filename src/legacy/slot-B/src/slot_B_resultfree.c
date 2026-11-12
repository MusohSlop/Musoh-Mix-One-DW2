extern void *gPlayerMotion;
extern unsigned char gModelData[1248],gMotionData[384];
extern void FreeDispBuffer(void),FreeMotionData(void *),FreeModelData(void *),free(void *);
void FreeResultModel(void){FreeDispBuffer();if(gPlayerMotion)free(gPlayerMotion);FreeMotionData(gMotionData);FreeModelData(gModelData);}
extern void *pWinCamData,*pLoseCamData;
extern unsigned char GameView[192];
extern int PlayBackDataOfView(void *,void *);
int StartWinOfView(void){return PlayBackDataOfView(GameView,pWinCamData);}
int StartLoseOfView(void){return PlayBackDataOfView(GameView,pLoseCamData);}
