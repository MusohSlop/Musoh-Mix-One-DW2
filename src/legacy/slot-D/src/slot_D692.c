struct Act692{int active;unsigned duration,start,unused;unsigned char*data;};
struct Pad692{unsigned pad0,initialized,pad1[2],count;unsigned char pad2[10],direct[6];struct Act692 act[2];};
extern struct Pad692 g_aPadInfo[2];
extern int scePadSetActDirect(int,int,unsigned char*);
void StopActuator(unsigned port){if(port<2){struct Pad692*p=&g_aPadInfo[port];unsigned i;for(i=0;i<p->count;i++){p->act[i].duration=0;p->act[i].active=0;p->direct[i]=0;}if(p->count)scePadSetActDirect(port,0,p->direct);}}
