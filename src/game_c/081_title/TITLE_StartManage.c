#include "081_title.h"
extern int TitleStartAlpha,TitleBgColor,TitleStartDisp;
int TITLE_StartManage(void){
 int frame=0,result;
 while(1){
  result=TITLE_STEP_FINISHED;if(TitleWorldTimer>=901)break;
  if(pad_data){TitleWorldTimer=0;if(pad_tr&8){msSeOnMenu(2,112);result=1;break;}}
  {int p=frame%144;
   if(p<48)TitleStartAlpha=128;
   else if(p<96)TitleStartAlpha=128-(p-48)*2;else TitleStartAlpha=128-(144-p)*2;
  }
  TITLE_VSync();frame++;TitleWorldTimer++;
 }
 if(result==1){int limit=-1,i,color=128;
  for(i=16;i>=0;i--){int alpha=TitleStartAlpha-8;TitleBgColor=color;color-=2;if(alpha<=limit)alpha=0;TitleStartAlpha=alpha;TITLE_VSync();}
  TitleStartDisp=0;
 }
 return result;
}
