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
void KPutsPlAnimeSet2(unsigned int id,unsigned int mode,int a,int b,int c,int d,int e,int f,int g){if(id<128&&kc.entry[id].active){unsigned int i;switch(mode){case 10:case 11:case 12:case 13:for(i=kc.entry[id].start;i<=kc.entry[id].end;i++)KPutsSpAnimeSet(i,mode,a,b,c,d,e,f,g);break;}}}
#else
typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct State{unsigned char pad[0x12e80];Entry entry[256];}State;
extern State kc;
extern void KPutsSpAnimeSet(unsigned int,int,int,int,int,int,int,int,int);
void KPutsPlAnimeSet2(unsigned int id,unsigned int mode,int a,int b,int c,int d,int e,int f,int g){if(id<256&&kc.entry[id].active){unsigned int i;switch(mode){case 10:case 11:case 12:case 13:for(i=kc.entry[id].start;i<=kc.entry[id].end;i++)KPutsSpAnimeSet(i,mode,a,b,c,d,e,f,g);break;}}}
#endif
