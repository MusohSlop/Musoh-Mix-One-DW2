struct Mobj33 {unsigned char pad0[0x56];unsigned char a,b,c,d;unsigned short e,f;unsigned char tail[2];};
struct Bobj33 {unsigned char pad[8];unsigned char type,x,flag,active;unsigned short y,z;};
extern void *GetCobjHeap(int);
extern void LinkMobjList(struct Mobj33*),LinkBobjList(struct Bobj33*);
struct Mobj33 *NewMobjList(void){struct Mobj33 *p=GetCobjHeap(0x60);if(!p)return 0;LinkMobjList(p);p->a=0;p->e=0;p->f=0;p->b=0;p->d=0;return p;}
struct Bobj33 *NewBobjList(unsigned char type){struct Bobj33 *p=GetCobjHeap(0x10);if(!p)return 0;LinkBobjList(p);p->active=1;p->flag=type==100;p->type=type;p->z=0;return p;}
struct Shadow33 {unsigned char pad[0x380];};
extern struct Shadow33 Object_shadow[32];
extern void InitShadow(void*,float);
void init_object_shadows(void){int i;struct Shadow33 *p=Object_shadow;for(i=31;i>=0;i--,p++)InitShadow(p->pad+16,100.0f);}
