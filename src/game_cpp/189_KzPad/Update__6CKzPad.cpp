#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define KZPAD_EXID_ENTRY 2   /* SLUS_200.79 Update case 40: scePadInfoMode(.., 2, 2) */
#define KZPAD_MAINMODE_LOCK 2 /* SLUS_200.79 Update case 41: scePadSetMainMode(.., 1, 2) */
#else
#define KZPAD_EXID_ENTRY 0
#define KZPAD_MAINMODE_LOCK 3
#endif
#pragma interface
struct PadSnapshot{unsigned int words[3];};
extern "C"{int scePadGetState(int,int),scePadInfoMode(int,int,int,int),scePadSetMainMode(int,int,int,int),scePadInfoAct(int,int,int,int),scePadSetActAlign(int,int,unsigned char*);void Trace__FPCce(const char*,...);extern unsigned char g_bActAlign[6];}
class CKzPad{
public:
 char buffer[256];int port,slot,reserved,state,type;char padding[8];PadSnapshot current,previous;
 int Read();void Update();
 int GetState(){return scePadGetState(port,slot);}
 int GetMode(int kind,int entry){return scePadInfoMode(port,slot,kind,entry);}
 int SetMainMode(int mode,int lock){return scePadSetMainMode(port,slot,mode,lock);}
 int ActuatorCount(){return scePadInfoAct(port,slot,-1,0);}
 int SetActuatorAlignment(){return scePadSetActAlign(port,slot,g_bActAlign);}
};
void CKzPad::Update(){
 previous=current;
 int connection=GetState();
 if(!connection){Trace__FPCce("Discon!!!\n");state=0;}
 switch(state){
  case 0:{
   if(connection!=6&&connection!=2)return;
   int id=GetMode(1,0);if(!id)return;
   int extended=GetMode(2,0);if(extended>0)id=extended;
   switch(id){
    case 2:state=99;break;
    case 3:state=99;break;
    case 4:state=40;break;
    case 5:state=99;break;
    case 6:state=99;break;
    case 7:state=70;break;
    case 0x100:case 0x300:state=99;break;
    default:state=99;break;
   }
   break;
  }
  case 40:if(!GetMode(2,KZPAD_EXID_ENTRY)){state=99;break;}state++;
  case 41:if(SetMainMode(1,KZPAD_MAINMODE_LOCK)==1)state++;break;
  case 42:if(GetState()!=5)state=0;break;
  case 70:
   if(!ActuatorCount())state=99;
   g_bActAlign[0]=0;g_bActAlign[1]=1;
   for(int i=2;i<6;i++)g_bActAlign[i]=0xff;
   if(SetActuatorAlignment())state++;
   break;
  case 71:if(GetState()!=5)state=99;break;
  default:{
   if(connection!=6&&connection!=2)return;
   int id=Read();if(!id)return;
   if(type&&id!=type){type=0;state=0;}
   type=id;break;
  }
 }
}
