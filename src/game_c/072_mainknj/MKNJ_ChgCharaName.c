/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D124.c (wave 2, n5c). */
typedef unsigned long long u64;
struct Name124 {unsigned char used,width;unsigned short tile;};
extern struct Name124 MKNJ_Tex[256];
extern volatile int gScreenX;
#include "region.h"
#if DW2_REGION == DW2_REGION_DE /* Germany: 22 name cells */
#define SCN_CELLS 22
#elif DW2_REGION == DW2_REGION_FR /* France: 21 name cells */
#define SCN_CELLS 21
#else
#define SCN_CELLS 15
#endif
#if DW2_REGION >= DW2_REGION_US
/* US: up to 15 ASCII cells (32x32, mojimember row 2, clamped to cell 47), one 256-byte packet each;
   each UV word is read from rect just before its store, then the CLAMP word; new 5th argument unused. */
extern unsigned char *chara_name[256];
extern char mojimember[3][48];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern unsigned char ToUpper(unsigned char);   /* as defined */
#else
extern int ToUpper(int);
#endif
extern unsigned int strlen(const unsigned char*);

static inline unsigned int MKNJ_MojiIndex(int ch)
{
    char c = ToUpper(ch);
    unsigned int j;

    for (j = 0; j < 48; j++)
        if (c == mojimember[2][j])
            break;
    return j < 48 ? j : 47;
}
void MKNJ_ChgCharaName(unsigned char*p,int name,int x,int size,int unused,int container){
 unsigned cells=SCN_CELLS; /* FAKEMATCH: cell count as a local: its spilled constant orders the loop-invariant setup (mojimember bases s1/s7) */
 unsigned char *s=chara_name[(unsigned char)name];
 unsigned len=strlen(s),i,j;
 struct Name124 *tex=&MKNJ_Tex[name];
 int space=container-tex->width,pos,rect[6];
 if(space<0)space=0;
 for(i=0;i<cells;i++,s++){
 pos=(gScreenX+(x+space*(size/2)+i*size))*16;
 *(unsigned short*)(p+176)=pos;*(unsigned short*)(p+224)=pos;
 pos+=size*16;
 *(unsigned short*)(p+248)=*(unsigned short*)(p+200)=pos;
 if(i<len)j=MKNJ_MojiIndex(*s);else j=MKNJ_MojiIndex(' ');
 rect[0]=(j%8)*32;rect[1]=(j/8)*32;
 rect[4]=rect[0]+32;rect[5]=rect[1]+32;
 {
 int u0, v0, u1, v1;
 u0=(unsigned short)rect[0]*16;
 *(unsigned short*)(p+168)=u0;
 v0=(unsigned short)rect[1]*16;
 *(unsigned short*)(p+170)=v0;
 u1=(unsigned short)rect[4]*16;
 *(unsigned short*)(p+192)=u1;
 *(unsigned short*)(p+194)=v0;
 *(unsigned short*)(p+216)=u0;
 v1=(unsigned short)rect[5]*16;
 *(unsigned short*)(p+218)=v1;
 *(unsigned short*)(p+240)=u1;
 *(unsigned short*)(p+242)=v1;
 *(u64*)(p+32)=10|((u64)rect[0]<<4)|((u64)(rect[4]-1)<<14)|((u64)rect[1]<<24)|((u64)(rect[1]+31)<<34);
 }
 p+=256;
 }
}
#else
void MKNJ_ChgCharaName(unsigned char*p,int name,int x,int size,int container){
 struct Name124 *tex=&MKNJ_Tex[name];
 int space=container-tex->width,pos,rect[6];unsigned tile;
 if(space<0)space=0;
 pos=(gScreenX+(x+space*(size/2)))*16;
 *(unsigned short*)(p+176)=pos;*(unsigned short*)(p+224)=pos;
 pos+=tex->width*size*16;
 *(unsigned short*)(p+248)=*(unsigned short*)(p+200)=pos;
 tile=tex->tile;
 rect[0]=(tile%42)*24;rect[1]=(tex->tile/42)*24;
 rect[4]=rect[0]+tex->width*24;rect[5]=rect[1]+24;
 *(u64*)(p+32)=10|((u64)rect[0]<<4)|((u64)(rect[4]-1)<<14)|((u64)rect[1]<<24)|((u64)(rect[1]+23)<<34);
 {
 int u0=(unsigned short)rect[0]*16, v0=(unsigned short)rect[1]*16;
 int u1=(unsigned short)rect[4]*16, v1=(unsigned short)rect[5]*16;
 *(unsigned short*)(p+168)=u0;
 *(unsigned short*)(p+170)=v0;
 *(unsigned short*)(p+192)=u1;
 *(unsigned short*)(p+218)=v1;
 *(unsigned short*)(p+216)=u0;
 *(unsigned short*)(p+240)=u1;
 *(unsigned short*)(p+242)=v1;
 *(unsigned short*)(p+194)=v0;
 }
}
#endif
