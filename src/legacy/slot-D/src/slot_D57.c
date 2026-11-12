struct Object57 {unsigned char pad[0x16];unsigned short flags;};
struct Mobj57 {unsigned char pad0[0x48];struct Object57 *object;unsigned char pad1[8];unsigned char index,pad2,active,state,pad3,pad4;unsigned short timer;unsigned char tail[4];};
extern unsigned long long eventTable;
extern int SetMobjPos(struct Mobj57*,int,int,float);
int SetAppearance(struct Mobj57*p){if(!p->state)p->object->flags&=~1;else p->object->flags|=1;p->active=0;p->state^=1;p->timer=0;eventTable&=~(1<<(p->index&31));return 1;}
int SetSlidingDoorV(struct Mobj57*p){float step=-100.0f;if(!p->state)step=100.0f;if(!SetMobjPos(p,1,10,step)){p->active=0;p->state^=1;p->timer=0;eventTable&=~(1<<(p->index&31));}return 1;}
