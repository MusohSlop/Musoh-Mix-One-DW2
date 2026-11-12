typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct State{unsigned char pad[0x12e80];Entry entry[256];}State;
extern State kc;
extern void KPutsSpAnimeSet(unsigned int,int,int,int,int,int,int,int,int);
void KPutsPlAnimeSet2(unsigned int id,unsigned int mode,int a,int b,int c,int d,int e,int f,int g){if(id<256&&kc.entry[id].active){unsigned int i;switch(mode){case 10:case 11:case 12:case 13:for(i=kc.entry[id].start;i<=kc.entry[id].end;i++)KPutsSpAnimeSet(i,mode,a,b,c,d,e,f,g);break;}}}
