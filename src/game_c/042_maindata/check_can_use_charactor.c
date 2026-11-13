#include "042_maindata.h"
#define GS(off) (*(int *)((char *)&gstatus + (off)))
#define CAN(st, off) if(stage==(st)&&(GS(off)||GS(0x1e30)))ok=1;
int check_can_use_charactor(int chara,int stage)
{
 int ok=0;
 if(GS(0x1e2c)?1:GS(0x1d60+chara*4)!=0){
  if(maindata.stage==4){
   switch(chara){
   case 9:case 12:case 17:case 18:case 27:ok=0;break;
   default:ok=1;break;
   }
  }
  else if(GS(0x1e24))ok=1;
  else switch(chara){
  case 0:case 1:case 2:case 10:case 14:case 19:case 20:case 26:
   CAN(0,0x1dd0) else CAN(1,0x1dd4) else CAN(3,0x1ddc) else CAN(6,0x1e08) else CAN(7,0x1dec)
   break;
  case 3:case 4:case 5:case 11:case 21:case 22:case 23:
   CAN(0,0x1dd0) else CAN(1,0x1dd4) else CAN(2,0x1dd8) else CAN(3,0x1dfc) else CAN(4,0x1e00) else CAN(5,0x1e04) else CAN(7,0x1e0c)
   break;
  case 6:case 7:case 8:case 13:case 15:case 16:case 24:case 25:
   CAN(0,0x1dd0) else CAN(1,0x1dd4) else CAN(4,0x1de0) else CAN(5,0x1de4) else CAN(6,0x1de4)
   break;
  case 18:
   CAN(1,0x1dd4) else CAN(2,0x1df8)
   break;
  case 9:case 12:case 17:
   CAN(1,0x1df4)
   break;
  case 27:
   CAN(0,0x1df0)
   break;
  }
 }
 return ok;
}
