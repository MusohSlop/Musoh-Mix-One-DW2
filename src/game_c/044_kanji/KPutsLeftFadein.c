#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_WIN 0x48de0
#else
#define KC_WIN 0x271e0
#endif
typedef struct Entry{unsigned int active,pad,start,end,unk10,unk14;}Entry;
typedef struct State{unsigned char pad[KC_WIN];unsigned int mode;unsigned char pad2[0x27268-0x271e4];Entry entry[128];}State;
extern State kc;
extern void KPutsSpAnimeSet(unsigned int,int,int,int,int,int,int,int,int);
static __inline__ void fade(unsigned int id,int time){if(id<128&&kc.entry[id].active){unsigned int i;for(i=kc.entry[id].start;i<=kc.entry[id].end;i++)KPutsSpAnimeSet(i,14,time,0,0,0,0,0,0);}}

extern unsigned int KPutsMain(const unsigned char*,int,unsigned int,int);
unsigned int KPutsLeftFadein(const unsigned char*s,int time){unsigned int id;id=KPutsMain(s,0,128,1);fade(id,time);return id;}
#else
typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct State{unsigned char pad[0x12de0];unsigned int mode;unsigned char pad2[0x9c];Entry entry[256];}State;
extern State kc;
extern void KPutsSpAnimeSet(unsigned int,int,int,int,int,int,int,int,int);
static __inline__ void fade(unsigned int id,int time){if(id<256&&kc.entry[id].active){unsigned int i;for(i=kc.entry[id].start;i<=kc.entry[id].end;i++)KPutsSpAnimeSet(i,14,time,0,0,0,0,0,0);}}

extern unsigned int KPutsMain(const unsigned char*,int,unsigned int);
unsigned int KPutsLeftFadein(const unsigned char*s,int time){unsigned int id;kc.mode=2;id=KPutsMain(s,0,256);fade(id,time);kc.mode=0;return id;}
#endif
