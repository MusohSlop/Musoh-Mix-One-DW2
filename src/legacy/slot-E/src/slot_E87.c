typedef unsigned char u8;
typedef struct { u8 pad[508];unsigned short age,pad1[3],frame,first,last,period,tick; } Fire;
extern int g_bEventNow;
extern void UnlinkList(void *);
extern void InitEvFireSmokeShipOne(void *,int,int,int);
extern void Setsheet_objST(void *);
void ExecEvFireGObjectTent(Fire *self) {
    unsigned int next;
    if(!g_bEventNow) { UnlinkList(self);return; }
    if(!(self->age&15)) InitEvFireSmokeShipOne((u8 *)self+352,3,32,2);
    if(++self->tick>=self->period) {
        next=self->frame+1;
        if(next>=self->last) next=self->first;
        self->frame=next;
        Setsheet_objST(self);
        self->tick=0;
    }
    ++self->age;
}
