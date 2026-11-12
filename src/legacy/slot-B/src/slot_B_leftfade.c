typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct State{unsigned char pad[0x12e80];Entry entry[256];}State;
extern State kc;
extern void KPutsSpAnimeSet(unsigned int,int,int,int,int,int,int,int,int);
void KPutsLeftFade(unsigned int id,int time){if(id<256&&kc.entry[id].active){unsigned int i;for(i=kc.entry[id].start;i<=kc.entry[id].end;i++)KPutsSpAnimeSet(i,14,time,0,0,0,0,0,0);}}
