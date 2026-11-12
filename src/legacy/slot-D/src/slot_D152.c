struct Act148{int active;int duration;unsigned start,unused;unsigned char*data;};
struct Pad148{unsigned pad0,initialized,pad1[2],count;unsigned char pad2[10],direct[6];struct Act148 act[2];};
extern struct Pad148 g_aPadInfo[2];
extern unsigned g_ui32PadVTimer;
extern unsigned char oneShot148[2];
extern void scePadSetActDirect(unsigned,int,unsigned char*);
void DriveActuator(unsigned port,unsigned index){
 if(port<2){
  struct Pad148*p=&g_aPadInfo[port];
  if(p->initialized&&index<p->count){
   struct Act148*a=&p->act[index];
   unsigned delta=g_ui32PadVTimer-a->start;int changed;
   a->start=g_ui32PadVTimer;
   if(a->active){
    int remaining=a->duration-delta;
    if(remaining>0){a->duration=remaining;changed=0;}
    else{
     unsigned level=*++a->data;
     p->direct[index]=level;
     if(level){level=*++a->data;if(!level)p->direct[index]=0;else a->duration=level;}
     a->active=(level!=0);changed=1;
    }
   }else changed=0;
   if(changed)scePadSetActDirect(port,0,p->direct);
  }
 }
}
