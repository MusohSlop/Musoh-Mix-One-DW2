typedef unsigned long long u64;
extern u64 SPTEX_TAG[2];
void init_spritex_tag(u64*p,u64 texture,int mode){u64*q;u64 t;p[0]=SPTEX_TAG[0];if(!mode)t=SPTEX_TAG[1];else t=(SPTEX_TAG[1]&~15ULL)|7;q=p+2;p[1]=t;p[0]++;q[0]=texture;q[1]=((u64)mode<<9)|0x156;q[2]=0x180808080ULL;}
