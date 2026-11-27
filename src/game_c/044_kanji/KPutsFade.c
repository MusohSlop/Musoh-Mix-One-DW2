#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_ENTRY 0x48e68
#else
#define KC_ENTRY 0x27268
#endif
typedef struct Entry{unsigned int active,pad,start,end,unk10,unk14;}Entry;
typedef struct State{unsigned char pad[KC_ENTRY];Entry entry[128];}State;
extern State kc;
extern void KPutsSpAnimeSet(unsigned int,int,int,int,int,int,int,int,int);
static __inline__ void animate(unsigned int id,int mode,int time){if(id<128&&kc.entry[id].active){unsigned int i;for(i=kc.entry[id].start;i<=kc.entry[id].end;i++)KPutsSpAnimeSet(i,mode,time,0,0,0,0,0,0);}}

void KPutsFade(unsigned int id,int on,int time){if(on)animate(id,8,time);else animate(id,9,time);}
#else
typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct State{unsigned char pad[0x12e80];Entry entry[256];}State;
extern State kc;
extern void KPutsSpAnimeSet(unsigned int,int,int,int,int,int,int,int,int);
static __inline__ void animate(unsigned int id,int mode,int time){if(id<256&&kc.entry[id].active){unsigned int i;for(i=kc.entry[id].start;i<=kc.entry[id].end;i++)KPutsSpAnimeSet(i,mode,time,0,0,0,0,0,0);}}

void KPutsFade(unsigned int id,int on,int time){if(on)animate(id,8,time);else animate(id,9,time);}
#endif
