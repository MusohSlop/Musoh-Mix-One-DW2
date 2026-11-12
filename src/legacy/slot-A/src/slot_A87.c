typedef unsigned long long u64;
typedef union {u64 l[2];unsigned int w[4];} Quad;
extern Quad*sceVif1PkReserve(void*,int);
void set_mipmap_off(void*packet){Quad*p=sceVif1PkReserve(packet,24);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000005;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c038000;p++;p->l[0]=0x1000000000008002ULL;p->l[1]=14;p++;p->l[0]=96;p->l[1]=21;p++;p->l[0]=128;p->l[1]=59;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;}
