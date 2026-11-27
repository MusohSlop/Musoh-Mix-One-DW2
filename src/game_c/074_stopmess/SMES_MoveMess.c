#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
extern int SMES_Type,SMES_Action,SMES_Timer;
extern void SMES_StartMess(void),SMES_ActInMess(void),SMES_ActOutMess(void);
int SMES_MoveMess(int finish){
 int result=0;
 SMES_Timer++;
 if(SMES_Action==0){SMES_StartMess();if(SMES_Type)SMES_Action=1;else SMES_Action=2;SMES_Timer=0;}
 else if(SMES_Action==1){if(SMES_Timer>=FR(120)){SMES_Timer=0;SMES_Action=2;}}
 else if(SMES_Action==2){SMES_ActInMess();if(SMES_Timer>=32){SMES_Timer=0;SMES_Action=3;}}
 else if(SMES_Action==3){if(finish){SMES_Timer=0;SMES_Action=4;}}
 else if(SMES_Action==4){SMES_ActOutMess();if(SMES_Timer>=96){SMES_Timer=0;SMES_Action=5;}}
 else result=1;
 return result;
}
