#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): an effect-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct Smoke {unsigned char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad10[0x1a8];float angle;unsigned char pad2[0x48];unsigned short frame,first,end;} Smoke;
#else
typedef struct Smoke {unsigned char pad[0x1b8];float angle;unsigned char pad2[0x48];unsigned short frame,first,end;} Smoke;
#endif
extern void Setsheet_objST(void*),UnlinkList(void*);
void set_smoke(Smoke*p){Setsheet_objST(p);p->angle+=3.1415927f/64.0f;if(p->angle>3.1415927f)p->angle-=6.2831855f;else if(p->angle < -3.1415927f)p->angle+=6.2831855f;p->frame++;if(p->frame>=p->end)UnlinkList(p);}
