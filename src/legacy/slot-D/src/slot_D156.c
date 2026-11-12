struct Act156{int active,duration;unsigned start;unsigned char type,pad[3];unsigned char*data;};
struct Pad156{unsigned reset,initialized,alignPending,modePending,count,combination;unsigned char align[6],direct[6];struct Act156 act[2];};
extern struct Pad156 g_aPadInfo[2];
extern int scePadGetState(unsigned,int),scePadInfoMode(unsigned,int,int,int),scePadSetActAlign(unsigned,int,unsigned char*);
extern void InitOneActuator(unsigned),DriveActuator(unsigned,unsigned);
void ResetOneActuator(unsigned port){
 if(port<2){
  struct Pad156*p=&g_aPadInfo[port];int state=scePadGetState(port,0);unsigned i;
  if(state!=2&&state!=6)return;
  if(p->reset&&state==6){InitOneActuator(port);p->reset=0;}
  if(p->modePending){
   unsigned mode=scePadInfoMode(port,0,1,0)<<16;
   mode|=scePadInfoMode(port,0,2,0);
   if(mode!=p->combination){p->combination=mode;p->reset=1;}
   p->modePending=0;
  }else if(p->alignPending){if(scePadSetActAlign(port,0,p->align)==1)p->alignPending=0;}
  else for(i=0;i<p->count;i++)DriveActuator(port,i);
 }
}
