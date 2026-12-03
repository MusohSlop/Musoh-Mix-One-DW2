#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): an effect-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct Fire {unsigned char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad10[0x1f4];unsigned short frame,first,end,period,timer;} Fire;
#else
typedef struct Fire {unsigned char pad[0x204];unsigned short frame,first,end,period,timer;} Fire;
#endif
extern void Setsheet_objST(void*);
void set_fire(Fire*p){Setsheet_objST(p);if(p->timer<p->period)p->timer++;else{p->timer=0;p->frame++;if(p->frame>=p->end)p->frame=p->first;}}
