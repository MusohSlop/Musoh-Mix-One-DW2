struct Act691{int active;unsigned duration,start,unused;unsigned char*data;};
struct Pad691{unsigned pad0,initialized,pad1[2],count;unsigned char pad2[10],direct[6];struct Act691 act[2];};
extern struct Pad691 g_aPadInfo[2];
int isActuatorMoving(unsigned port){int r=0;if(port<2){struct Pad691*p=&g_aPadInfo[port];unsigned i;for(i=0;i<p->count;i++)r|=p->act[i].active;}return r;}
