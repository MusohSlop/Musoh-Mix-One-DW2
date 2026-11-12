extern int TitleFadeColor,TitleFadeAlpha,TitleLoadDisp;
extern void TITLE_Init(int,int),ReadSelectCharaModels(void),StartSectorReadList(void),wait_vsync(void),SetClearColor(int,int,int),TITLE_VSync(void),StopSectorReadList(void);
extern int TITLE_StartManage(void),TITLE_ModeManage(int*),TITLE_ContManage(int*),CheckSectorReadList(void);
int TITLE_Main(int mode,int skip){
 int result=3,state,i;
 state=skip!=0;
 TITLE_Init(mode,skip);ReadSelectCharaModels();StartSectorReadList();wait_vsync();SetClearColor(0,0,0);
 if(mode==1&&!skip){for(i=0;i<17;i++){TitleFadeAlpha=128-i*8;TitleFadeColor=255;TITLE_VSync();}}
 else {for(i=0;i<17;i++){TitleFadeAlpha=128-i*8;TitleFadeColor=0;TITLE_VSync();}}
 while(1){
  if(state==0)state=TITLE_StartManage();
  else if(state==1)state=TITLE_ModeManage(&result);
  else if(state==2)state=TITLE_ContManage(&result);
  else break;
 }
 if(result==4||result==6){TitleLoadDisp=1;while(!CheckSectorReadList())TITLE_VSync();TitleLoadDisp=0;}
 else StopSectorReadList();
 for(i=0;i<17;i++){TitleFadeColor=0;TitleFadeAlpha=i*8;TITLE_VSync();}
 wait_vsync();wait_vsync();return result;
}
