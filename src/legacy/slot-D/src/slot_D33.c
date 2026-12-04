#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Mobj33 {unsigned char pad0[0x40];void *dw2_p40[5];unsigned char dw2_pad54[2];unsigned char a,b,c,d;unsigned short e,f;unsigned char tail[2];};
#else
struct Mobj33 {unsigned char pad0[0x56];unsigned char a,b,c,d;unsigned short e,f;unsigned char tail[2];};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Bobj33 {void *pad[2];unsigned char type,x,flag,active;unsigned short y,z;};
#else
struct Bobj33 {unsigned char pad[8];unsigned char type,x,flag,active;unsigned short y,z;};
#endif
extern void *GetCobjHeap(int);
extern void LinkMobjList(struct Mobj33*),LinkBobjList(struct Bobj33*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
#include "dw2_carve.h"
/* PC (64-bit): the list nodes told to the digest (dw2_carve.h): 0x80 and 0x20 bytes on x86-64, 0x60 and 0x10 in the 32-bit program */
struct Mobj33 *NewMobjList(void){struct Mobj33 *p=GetCobjHeap(0x80);DW2_CARVE(p,0x80,0x60);if(!p)return 0;LinkMobjList(p);p->a=0;p->e=0;p->f=0;p->b=0;p->d=0;return p;}
#elif defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Mobj33 *NewMobjList(void){struct Mobj33 *p=GetCobjHeap(__SIZEOF_POINTER__ == 8 ? 0x80 : 0x60);if(!p)return 0;LinkMobjList(p);p->a=0;p->e=0;p->f=0;p->b=0;p->d=0;return p;}
#else
struct Mobj33 *NewMobjList(void){struct Mobj33 *p=GetCobjHeap(0x60);if(!p)return 0;LinkMobjList(p);p->a=0;p->e=0;p->f=0;p->b=0;p->d=0;return p;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
struct Bobj33 *NewBobjList(unsigned char type){struct Bobj33 *p=GetCobjHeap(0x20);DW2_CARVE(p,0x20,0x10);if(!p)return 0;LinkBobjList(p);p->active=1;p->flag=type==100;p->type=type;p->z=0;return p;}
#elif defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Bobj33 *NewBobjList(unsigned char type){struct Bobj33 *p=GetCobjHeap(__SIZEOF_POINTER__ == 8 ? 0x20 : 0x10);if(!p)return 0;LinkBobjList(p);p->active=1;p->flag=type==100;p->type=type;p->z=0;return p;}
#else
struct Bobj33 *NewBobjList(unsigned char type){struct Bobj33 *p=GetCobjHeap(0x10);if(!p)return 0;LinkBobjList(p);p->active=1;p->flag=type==100;p->type=type;p->z=0;return p;}
#endif
struct Shadow33 {unsigned char pad[0x380];};
extern struct Shadow33 Object_shadow[32];
extern void InitShadow(void*,float);
void init_object_shadows(void){int i;struct Shadow33 *p=Object_shadow;for(i=31;i>=0;i--,p++)InitShadow(p->pad+16,100.0f);}
