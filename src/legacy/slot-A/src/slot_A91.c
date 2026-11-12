typedef unsigned long long u64;
typedef union {u64 l[2];unsigned int w[4];} Quad;
extern Quad*sceVif1PkReserve(void*,int);
void set_alphatest_on(void*packet,int mode){Quad*p=sceVif1PkReserve(packet,28);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000006;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c048000;p++;p->l[0]=0x1000000000008003ULL;p->l[1]=14;p++;p->l[0]=0x8000000044ULL;p->l[1]=67;p++;if(mode)p->l[0]=0x5000f;else p->l[0]=0x51001;p->l[1]=72;p++;p->l[0]=0;p->l[1]=69;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;}
