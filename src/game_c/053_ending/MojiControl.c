#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: 50 line handles ("none" 128), one byte per character, lines 40 frames apart at y 364. */
typedef struct {char prefix[2624];unsigned handles[50];char pad[416];char *text,*cursor;} EndingData;
#else
typedef struct {char prefix[2624];unsigned handles[51];char pad[420];char *text,*cursor;} EndingData;
#endif
extern EndingData *ecp;
extern void KWindowPos(int,int),KPutsPlAnimeSet2(unsigned,int,int,int,int,int,int,int,int),KPutsPlconXYGet(unsigned,int,int*,int*),KPutsPlconClear(unsigned);
extern int KPuts(const char*);
extern char *strcat(char*,const char*);
#if DW2_REGION >= DW2_REGION_US
void MojiControl(int frame) {
 char buffer[128],*out;
 int x,y,line=frame/40;
 unsigned i;
 if(line<50 && frame%40==0) {
  unsigned j;
  KWindowPos(24,364);out=buffer;*out=0;
  for(j=0;j<120;j++) {
   if(*ecp->cursor=='\n') {
    if(j==0){strcat(out," ");out++;}
    ecp->cursor++;break;
   }
   if(!*ecp->cursor)break;
   *out++=*ecp->cursor++;
  }
  *out=0;
  ecp->handles[line]=KPuts(buffer);
  KPutsPlAnimeSet2(ecp->handles[line],10,728,0,-1,2,0,0,0);
  KPutsPlAnimeSet2(ecp->handles[line],11,40,0,0,0,0,0,0);
 }
 for(i=0;i<50;i++) {
  if(ecp->handles[i]<128) {
   KPutsPlconXYGet(ecp->handles[i],0,&x,&y);
   if(y==84){KPutsPlconClear(ecp->handles[i]);ecp->handles[i]=128;}
   else if(y==104)KPutsPlAnimeSet2(ecp->handles[i],12,40,0,0,0,0,0,0);
  }
 }
}
#else
void MojiControl(int frame) {
 char buffer[48],*out;
 int x,y,line=frame/28;
 unsigned i;
 if(line<51 && frame%28==0) {
  unsigned j;
  KWindowPos(24,416);out=buffer;*out=0;
  for(j=0;j<21;j++) {
   if(*ecp->cursor=='\n') {
    if(j==0){strcat(out,"\201\100");out+=2;}
    ecp->cursor++;break;
   }
   if(!*ecp->cursor)break;
   *out++=*ecp->cursor++;
   *out++=*ecp->cursor++;
  }
  *out=0;
  ecp->handles[line]=KPuts(buffer);
  KPutsPlAnimeSet2(ecp->handles[line],10,1664,0,-2,2,0,0,0);
  KPutsPlAnimeSet2(ecp->handles[line],11,28,0,0,0,0,0,0);
 }
 for(i=0;i<51;i++) {
  if(ecp->handles[i]<256) {
   KPutsPlconXYGet(ecp->handles[i],0,&x,&y);
   if(y==32){KPutsPlconClear(ecp->handles[i]);ecp->handles[i]=256;}
   else if(y==60)KPutsPlAnimeSet2(ecp->handles[i],12,28,0,0,0,0,0,0);
  }
 }
}
#endif
