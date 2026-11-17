/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D124.c (wave 2, n5c). */
typedef unsigned long long u64;
struct Name124 {unsigned char used,width;unsigned short tile;};
extern struct Name124 MKNJ_Tex[256];
extern volatile int gScreenX;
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
