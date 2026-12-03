typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): an effect-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct { u8 pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));u8 dw2_pad10[492];unsigned short age,pad1[3],frame,first,last,period,tick; } Fire;
#else
typedef struct { u8 pad[508];unsigned short age,pad1[3],frame,first,last,period,tick; } Fire;
#endif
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
