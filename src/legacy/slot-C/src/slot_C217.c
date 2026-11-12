typedef struct Entry {unsigned int active,pad,index,pad2,start,end;} Entry;
typedef struct Anim {unsigned int active;unsigned char pad[36];} Anim;
typedef struct State {unsigned char pad[0x13e80];Entry entry[256];unsigned char pad2[16];unsigned int used[256],glyph[1792];unsigned char pad3[56];Anim anim[256][2];} State;
extern State kc;
void KPutsPtconClear(unsigned int id){if(kc.entry[id].active){unsigned int start,end;kc.used[kc.entry[id].index]=0;start=kc.entry[id].start;end=kc.entry[id].end;for(;start<=end;start++)kc.glyph[start]=2;kc.entry[id].active=0;kc.anim[id][0].active=0;kc.anim[id][1].active=0;}}
