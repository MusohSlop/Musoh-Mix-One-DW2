typedef unsigned long long u64;
extern u64 FL3_TAG[2],GR_TAG[2],SQ_TAG[2],TL_TAG[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the GIF tag (a copy of the template, NLOOP + 1) is not written; the recorders read PRIM and the colours after it */
void init_flat3_tag(u64*p,int mode){u64*q;q=p+2;q[0]=((u64)mode<<9)|0x143;q[1]=0x180808080ULL;q[3]=0x180808080ULL;q[5]=0x180808080ULL;}
void init_gour_tag(u64*p,int mode){u64*q;q=p+2;q[0]=((u64)mode<<9)|0x14c;q[1]=0x180808080ULL;q[3]=0x180808080ULL;q[5]=0x180808080ULL;q[7]=0x180808080ULL;}
void init_square_tag(u64*p,int mode){u64*q;q=p+2;q[0]=((u64)mode<<9)|0x142;q[1]=0x180808080ULL;q[3]=0x180808080ULL;q[5]=0x180808080ULL;q[7]=0x180808080ULL;q[9]=0x180808080ULL;}
void init_tile_tag(u64*p,int mode){u64*q;q=p+2;q[0]=((u64)mode<<9)|0x146;q[1]=0x180808080ULL;}
#else
#define COPY_TAG(p,t) (p)[0]=(t)[0];(p)[1]=(t)[1];(p)[0]++
void init_flat3_tag(u64*p,int mode){u64*q;COPY_TAG(p,FL3_TAG);q=p+2;q[0]=((u64)mode<<9)|0x143;q[1]=0x180808080ULL;q[3]=0x180808080ULL;q[5]=0x180808080ULL;}
void init_gour_tag(u64*p,int mode){u64*q;COPY_TAG(p,GR_TAG);q=p+2;q[0]=((u64)mode<<9)|0x14c;q[1]=0x180808080ULL;q[3]=0x180808080ULL;q[5]=0x180808080ULL;q[7]=0x180808080ULL;}
void init_square_tag(u64*p,int mode){u64*q;COPY_TAG(p,SQ_TAG);q=p+2;q[0]=((u64)mode<<9)|0x142;q[1]=0x180808080ULL;q[3]=0x180808080ULL;q[5]=0x180808080ULL;q[7]=0x180808080ULL;q[9]=0x180808080ULL;}
void init_tile_tag(u64*p,int mode){u64*q;COPY_TAG(p,TL_TAG);q=p+2;q[0]=((u64)mode<<9)|0x146;q[1]=0x180808080ULL;}
#endif
