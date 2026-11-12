struct Run156 {unsigned start;unsigned char type,pad[3];unsigned char*data;};
struct Act156{int active,duration;struct Run156 run;};
struct Pad156{unsigned reset,initialized,alignPending,modePending,count,combination;unsigned char align[6],direct[6];struct Act156 act[2];};
extern struct Pad156 g_aPadInfo[2];
extern int scePadGetState(unsigned,int),scePadInfoMode(unsigned,int,int,int),scePadSetActAlign(unsigned,int,unsigned char*);
extern void InitOneActuator(unsigned),DriveActuator(unsigned,unsigned);
extern unsigned scePadInfoAct(unsigned,int,int,int),g_ui32PadVTimer;
static __inline__ void InitRun(struct Run156*r,unsigned type){r->type=type;r->start=g_ui32PadVTimer;}
void InitOneActuator(unsigned port){
 if(port<2){
  struct Pad156*p=&g_aPadInfo[port];unsigned i;
  p->count=scePadInfoAct(port,0,-1,0);
  if(p->count>2)p->count=2;
  for(i=0;i<p->count;i++){
   InitRun(&p->act[i].run,scePadInfoAct(port,0,i,3));p->act[i].active=0;
   p->align[i]=i;p->direct[i]=0;
  }
  for(;i<6;i++){p->align[i]=255;p->direct[i]=255;}
  if(p->count)p->alignPending=1;
 }
}
