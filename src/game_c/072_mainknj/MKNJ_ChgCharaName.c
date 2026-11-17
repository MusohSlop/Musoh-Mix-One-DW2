/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D124.c (wave 2, n5c). */
typedef unsigned long long u64;
struct Name124 {unsigned char used,width;unsigned short tile;};
extern struct Name124 MKNJ_Tex[256];
extern volatile int gScreenX;
void MKNJ_ChgCharaName(unsigned char*p,int name,int x,int size,int container){
 int space=container-MKNJ_Tex[name].width,pos,rect[6];unsigned tile;
 if(space<0)space=0;
 pos=(gScreenX+(x+space*(size/2)))*16;
 *(unsigned short*)(p+176)=pos;*(unsigned short*)(p+224)=pos;
 pos+=MKNJ_Tex[name].width*size*16;
 *(unsigned short*)(p+248)=*(unsigned short*)(p+200)=pos;
 tile=MKNJ_Tex[name].tile;
 rect[0]=(tile%42)*24;rect[1]=(MKNJ_Tex[name].tile/42)*24;
 rect[4]=rect[0]+MKNJ_Tex[name].width*24;rect[5]=rect[1]+24;
 *(u64*)(p+32)=((u64)rect[0]<<4)|((u64)(rect[1]+23)<<34)|((u64)(rect[4]-1)<<14)|10|((u64)rect[1]<<24);
 *(unsigned short*)(p+168)=*(unsigned short*)(p+216)=(unsigned short)rect[0]*16;
 *(unsigned short*)(p+170)=*(unsigned short*)(p+194)=(unsigned short)rect[1]*16;
 *(unsigned short*)(p+192)=*(unsigned short*)(p+240)=(unsigned short)rect[4]*16;
 *(unsigned short*)(p+218)=*(unsigned short*)(p+242)=(unsigned short)rect[5]*16;
}
