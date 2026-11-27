/* inpyn.c: InpYNPutFadeIn (layout from legacy slot_C150.c). The dialog setup is written
   inline with the function's own counter i (the original shares one register for both loops). */
typedef unsigned long long u64;
typedef struct {char head[32];u64 words[14];} Packet150;
typedef struct {int enabled,time,fromx,fromy,tox,toy,unused0,unused1,period,delay;} Anim150;
typedef struct {Anim150 move,other;} Pair150;
typedef struct {
 char head[0x140];Packet150 packet[2][14];
 int active,mode;char gap1108[12];int textstate;char text[256];int handle0,handle1,fade;
 char gap1224[0x2d8];Pair150 movement[4];char gap163c[40];Anim150 blink;int visible[14];
} Dialog150;
extern Dialog150 *iyncp;
extern int iynid[168];
extern int Kajyuu(int,int,int,int),KPuts(const char*);
extern void InpYNKPutsEria(int);
#include "region.h"
#if DW2_REGION == DW2_REGION_FR
static const char choices[]="@@OUI@@@NON@@";
#elif DW2_REGION == DW2_REGION_DE
static const char choices[]="@@JA@@@@NEIN@";
#elif DW2_REGION >= DW2_REGION_US
static const char choices[]="@@YES@@@@NO@@";
#else
static const char choices[]="\x81\x40\x81\x40\x82\xcd\x82\xa2\x81\x40\x81\x40\x82\xa2\x82\xa2\x82\xa6\x81\x40";
#endif
static __inline__ void Move(Anim150*a,int x,int y,int endx,int period,int delay){
 a->enabled=1;a->time=0;a->fromx=x;a->fromy=y;a->tox=endx;a->period=period;a->delay=delay;
}
static __inline__ void Blink(Anim150*a,int first,int last,int period){
 a->enabled=1;a->time=1;a->fromx=first;a->fromy=0;a->tox=0;a->toy=last;a->unused0=0;a->unused1=0;a->period=period;a->delay=0;
}
void InpYNPutFadeIn(int frame){
 unsigned int i;Dialog150 *d;int fade=iyncp->fade;
 d=iyncp;
 if(fade==16){
   for(i=0;i<9;i++)d->visible[i]=1;
   if(d->mode){
    d->visible[12]=0;d->visible[13]=1;d->visible[11]=0;d->visible[10]=0;d->visible[9]=0;
    Blink(&d->blink,iynid[158],iynid[158]+32,60);
   }else{
    d->visible[13]=0;d->visible[10]=1;d->visible[12]=1;d->visible[11]=1;d->visible[9]=1;
    Move(&d->movement[0].move,2,2,30,60,30);
    if(d->visible[10])Move(&d->movement[1].move,2,2,0,60,0);
    {int direction=-2;
     if(d->visible[11])Move(&d->movement[2].move,direction,direction,30,60,30);
     if(d->visible[12])Move(&d->movement[3].move,direction,direction,0,60,0);
    }
   }
  if(iyncp->textstate==1){
   iyncp->textstate=2;InpYNKPutsEria(0);iyncp->handle0=KPuts(iyncp->text);
   InpYNKPutsEria(1);iyncp->handle1=KPuts(choices);
  }
  iyncp->active=2;
 }else{
  int alpha=Kajyuu(0,15-fade,128,fade);
  d=iyncp;
  for(i=0;i<9;i++){
   u64 *p=d->packet[frame][i].words;
   d->visible[i]=1;
   p[2]=(p[2]&~0xff000000ULL)|(u64)(alpha<<24);
   p[5]=(p[5]&~0xff000000ULL)|(u64)(alpha<<24);
   p[8]=(p[8]&~0xff000000ULL)|(u64)(alpha<<24);
   p[11]=(p[11]&~0xff000000ULL)|(u64)(alpha<<24);
  }
  d->visible[12]=0;d->visible[11]=0;d->visible[10]=0;d->visible[9]=0;d->visible[13]=0;
 }
}
