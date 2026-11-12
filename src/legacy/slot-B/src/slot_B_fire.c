typedef struct Fire {unsigned char pad[0x204];unsigned short frame,first,end,period,timer;} Fire;
extern void Setsheet_objST(void*);
void set_fire(Fire*p){Setsheet_objST(p);if(p->timer<p->period)p->timer++;else{p->timer=0;p->frame++;if(p->frame>=p->end)p->frame=p->first;}}
