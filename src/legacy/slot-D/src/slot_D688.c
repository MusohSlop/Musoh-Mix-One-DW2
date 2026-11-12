typedef unsigned long long u64;
extern u64 GT3_TAG[2],GT_TAG[2],GT_ST_TAG[2];
void init_gourtex3_tag(u64*p,u64 texture,int mode){u64*q;u64 t;p[0]=GT3_TAG[0];if(!mode)t=GT3_TAG[1];else t=(GT3_TAG[1]&~15ULL)|7;q=p+2;p[1]=t;p[0]++;q[1]=((u64)mode<<9)|0x15c;q[0]=texture;q[2]=0x180808080ULL;q[5]=0x180808080ULL;q[8]=0x180808080ULL;}
void init_gourtex_st_tag(u64*p,u64 texture,int mode){u64*q;u64 t;float one;u64 c;p[0]=GT_ST_TAG[0];if(!mode)t=GT_ST_TAG[1];else t=(GT_ST_TAG[1]&~15ULL)|7;q=p+2;p[1]=t;p[0]++;q[1]=((u64)mode<<9)|0x5c;q[0]=texture;one=1.0f;c=((u64)*(unsigned int*)&one<<32)|0x80808080ULL;q[3]=c;q[6]=c;q[9]=c;q[12]=c;}
void init_gourtex_tag(u64*p,u64 texture,int mode){u64*q;u64 t;p[0]=GT_TAG[0];if(!mode)t=GT_TAG[1];else t=(GT_TAG[1]&~15ULL)|7;q=p+2;p[1]=t;p[0]++;q[1]=((u64)mode<<9)|0x15c;q[0]=texture;q[2]=0x180808080ULL;q[5]=0x180808080ULL;q[8]=0x180808080ULL;q[11]=0x180808080ULL;}
