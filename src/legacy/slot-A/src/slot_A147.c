typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef union {u128 q;u64 l[2];unsigned int w[4];} Quad;
extern char gVif1Packet[64];
extern Quad*sceVif1PkReserve(void*,int);
extern void draw_stage_by_link_object_main(void*,void*,int);
void draw_stage_by_link_object(void*object,int mode){void*packet=gVif1Packet+*(int*)0x70003ffc*32;if(!mode){Quad*p=sceVif1PkReserve(packet,24);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000005;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c038000;p++;p->l[0]=0x1000000000008002ULL;p->l[1]=14;p++;p->l[0]=96;p->l[1]=21;p++;p->l[0]=128;p->l[1]=59;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;}draw_stage_by_link_object_main(packet,object,mode);}
