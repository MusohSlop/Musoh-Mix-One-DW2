#include "region.h"
#if DW2_REGION >= DW2_REGION_US
extern void KPutsPlconClear(unsigned int);
void KPutsClear(void){unsigned int i;for(i=0;i<128;i++)KPutsPlconClear(i);}
#else
typedef struct Entry {unsigned int active,pad,start,end;} Entry;
typedef struct Anim {unsigned int active;unsigned char pad[36];} Anim;
typedef struct State {unsigned char pad[0x12e80];Entry entry[256];unsigned char pad2[0x8848];Anim anim[256];} State;
extern State kc;
extern void KPutsPtconClear(unsigned int);
static __inline__ void clear_one(unsigned int id){if(id<256&&kc.entry[id].active){unsigned int start=kc.entry[id].start,end=kc.entry[id].end;for(;start<=end;start++)KPutsPtconClear(start);kc.entry[id].active=0;kc.anim[id].active=0;}}

void KPutsClear(void){unsigned int i;for(i=0;i<256;i++)clear_one(i);}
#endif
