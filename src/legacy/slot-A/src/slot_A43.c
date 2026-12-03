typedef unsigned long long u64;
extern u64 GT3_TAG[2],GT_TAG[2],GT_ST_TAG[2],SPTEX_TAG[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the GIF tag (a copy of SPTEX_TAG) is not written; the recorders read the sprites' words after it */
void init_spritex_with_tag(u64*p,u64*q,u64 texture,unsigned int count,int mode){unsigned int i;(void)p;for(i=0;i<count;i++,q+=8){q[0]=texture;q[1]=((u64)mode<<9)|0x156;q[2]=0x180808080ULL;}}
#else
#define COPY_MODE_TAG(p,t,mode) (p)[0]=(t)[0];if(!(mode))(p)[1]=(t)[1];else(p)[1]=((t)[1]&~15ULL)|7
void init_spritex_with_tag(u64*p,u64*q,u64 texture,unsigned int count,int mode){unsigned int i;COPY_MODE_TAG(p,SPTEX_TAG,mode);for(i=0;i<count;i++,q+=8){q[0]=texture;q[1]=((u64)mode<<9)|0x156;q[2]=0x180808080ULL;}}
#endif
