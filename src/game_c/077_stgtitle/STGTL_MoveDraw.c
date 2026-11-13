/* Draft imported from legacy slot-A artifacts/slot_A364/stage.c (equal size, not iterated). */
struct Scratchpad{unsigned char reserved[0x3ffc];volatile int activeFrame;};
typedef unsigned long long U64;
struct Tex {int x,y,u,v,w,h,pad[2];};
extern struct Tex StgTLBgTexInfo,StgTLFontTexInfo[2];
extern unsigned char StgTL_Pkt[2][640],gVif1Packet[2][32];
extern int gScreenX,gScreenY,gResV_div;
extern void sceVif1PkRef(void*,void*,int,int,int,int);
static __inline__ void UV(unsigned char*p,int*r){
 *(unsigned short*)(p+168)=((unsigned short*)r)[0]<<4;
 *(unsigned short*)(p+170)=((unsigned short*)r)[2]<<4;
 *(unsigned short*)(p+184)=((unsigned short*)r)[4]<<4;
 *(unsigned short*)(p+186)=((unsigned short*)r)[6]<<4;
}
static __inline__ void XY(unsigned char*p,int*r,int z,int a){
 *(unsigned short*)(p+176)=(gScreenX+((unsigned short*)r)[0])<<4;
 *(unsigned short*)(p+178)=(gScreenY+r[1]/gResV_div)<<4;
 *(int*)(p+180)=z;
 *(unsigned short*)(p+192)=(gScreenX+((unsigned short*)r)[4])<<4;
 *(unsigned short*)(p+194)=(gScreenY+r[3]/gResV_div)<<4;
 *(int*)(p+196)=z;
 *(U64*)(p+160)=((U64)a<<24)|0x100808080ULL;
}
void STGTL_MoveDraw(int t){
 unsigned char*base=StgTL_Pkt[(((struct Scratchpad*)0x70000000)->activeFrame)],*p=base+16;
 struct Tex*d=&StgTLBgTexInfo;int r[4],a,delta;
 if((unsigned)t<256)a=128;
 else if((unsigned)(t-256)<32){delta=(t-256)*2;a=(32-(t-256))*4;
 r[0]=d->u+delta;r[1]=d->v+delta;r[2]=d->u+d->w-delta;r[3]=d->v+d->h-delta;UV(p,r);
 }else a=0;
 *(unsigned short*)(p+176)=(gScreenX-t)<<4;
 *(unsigned short*)(p+178)=(gScreenY+(-(int)t)/gResV_div)<<4;
 *(int*)(p+180)=1;
 *(unsigned short*)(p+192)=(gScreenX+640+t)<<4;
 *(unsigned short*)(p+194)=(gScreenY+((int)t+432)/gResV_div)<<4;
 *(int*)(p+196)=1;
 *(U64*)(p+160)=((U64)a<<24)|0x100808080ULL;
 p=base+224;d=&StgTLFontTexInfo[0];
 if((unsigned)t<64){delta=320-t*5;a=128;r[0]=d->x-delta;r[1]=d->y-delta;r[2]=d->x+d->w+delta;r[3]=d->y+d->h;}
 else if((unsigned)(t-64)<192){a=128;r[0]=d->x;r[1]=d->y;r[2]=d->x+d->w;r[3]=d->y+d->h;}
 else if((unsigned)(t-256)<32){delta=(t-256)*5;a=(32-(t-256))*4;r[0]=d->x-delta;r[1]=d->y-delta;r[2]=d->x+d->w+delta;r[3]=d->y+d->h;}
 else {a=0;r[0]=r[1]=r[2]=r[3]=0;}
 XY(p,r,65535,a);
 p=base+432;d=&StgTLFontTexInfo[1];
 if((unsigned)(t-32)<64){delta=320-(t-32)*5;a=128;r[0]=d->x-delta;r[1]=d->y;r[2]=d->x+d->w+delta;r[3]=d->y+d->h+delta;}
 else if((unsigned)(t-96)<160){a=128;r[0]=d->x;r[1]=d->y;r[2]=d->x+d->w;r[3]=d->y+d->h;}
 else if((unsigned)(t-256)<32){delta=(t-256)*5;a=(32-(t-256))*4;r[0]=d->x-delta;r[1]=d->y;r[2]=d->x+d->w+delta;r[3]=d->y+d->h+delta;}
 else {a=0;r[0]=r[1]=r[2]=r[3]=0;}
 XY(p,r,65535,a);
 sceVif1PkRef(gVif1Packet[(((struct Scratchpad*)0x70000000)->activeFrame)],base,40,0,0,0);
}
