#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define KC_SP_EN 0x52b1c
#elif DW2_REGION >= DW2_REGION_US
#define KC_SP_EN 0x2cb9c
#else
#define KC_SP_EN 0x176c4
#endif
typedef unsigned long long U64;
typedef struct Anim{int active,mode,first,second,third,pause,pad[2],time,counter;}Anim;
typedef struct State{unsigned char pad[KC_SP_EN];int enabled;Anim anim[256][2];}State;
typedef struct Vertex{U64 pad,blend,color;}Vertex;
typedef struct Packet{unsigned char pad[0x20];Vertex vertex[4];}Packet;
extern State kc;extern Packet*KspbufSelect(int,int);extern int Kajyuu(int,int,int,int);
void KPutsSPControlUpDown(int id){Anim*p=&kc.anim[id][1];if(kc.enabled&&p->active){Vertex*v=KspbufSelect(1,id)->vertex;int start,end,time,elapsed;if(p->counter<p->first){start=0;end=128;time=p->first;elapsed=p->counter;}else if(p->counter<p->second){start=128;end=128;time=p->second-p->first;elapsed=p->counter-p->first;}else if(p->counter<p->third){start=128;end=0;time=p->third-p->second;elapsed=p->counter-p->second;}else if(p->counter<=p->time){start=0;end=0;time=p->time-p->third;elapsed=p->counter-p->third;}else{p->counter=0;return;}if(p->counter>p->time){p->counter=0;return;}if(p->pause<=0){int a;U64 c0,c1,c2,c3;v[0].blend=0x35c;a=Kajyuu(start,time-elapsed,end,elapsed);a=(int)((unsigned int)a<<24);c0=(v[0].color&0xffffffff00ffffffULL)|a;c1=(v[1].color&0xffffffff00ffffffULL)|a;c2=(v[2].color&0xffffffff00ffffffULL)|a;c3=(v[3].color&0xffffffff00ffffffULL)|a;v[0].color=c0;v[1].color=c1;v[2].color=c2;v[3].color=c3;p->counter++;}else{U64 c0=v[0].color&0xffffffff00ffffffULL,c1=v[1].color&0xffffffff00ffffffULL,c2=v[2].color&0xffffffff00ffffffULL,c3=v[3].color&0xffffffff00ffffffULL;v[0].blend=0x35c;v[0].color=c0;v[1].color=c1;v[2].color=c2;v[3].color=c3;p->pause--;p->counter=0;}}}
