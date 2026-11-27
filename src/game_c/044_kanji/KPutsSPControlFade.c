#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define KC_SP_EN 0x52b1c
#elif DW2_REGION >= DW2_REGION_US
#define KC_SP_EN 0x2cb9c
#else
#define KC_SP_EN 0x176c4
#endif
typedef unsigned long long U64;
typedef struct Anim{int active,mode,pad[6],time,counter;unsigned char tail[40];}Anim;
typedef struct State{unsigned char pad[KC_SP_EN];int enabled;unsigned char pad2[40];Anim anim[256];}State;
typedef struct Vertex{U64 pad,blend,color;}Vertex;
typedef struct Packet{unsigned char pad[32];Vertex vertex[4];}Packet;
extern State kc;extern Packet*KspbufSelect(int,int);extern int Kajyuu(int,int,int,int);
void KPutsSPControlFade(int id){Anim*p=&kc.anim[id];Vertex*v;if(kc.enabled&&p->active){v=KspbufSelect(1,id)->vertex;if(p->counter<=p->time){switch(p->mode){case 8:case 9:{int a,x,y;U64 c0,c1,c2,c3;v[0].blend=0x35c;if(p->mode==8){x=128;y=0;}else{x=0;y=128;}a=Kajyuu(x,p->time-p->counter,y,p->counter);a<<=24;c0=(v[0].color&0xffffffff00ffffffULL)|a;c1=(v[1].color&0xffffffff00ffffffULL)|a;c2=(v[2].color&0xffffffff00ffffffULL)|a;c3=(v[3].color&0xffffffff00ffffffULL)|a;v[0].color=c0;v[1].color=c1;v[2].color=c2;v[3].color=c3;}break;}p->counter++;}else{switch(p->mode){case 8:v[0].blend=0x35c;break;case 9:v[0].blend=0x31c;break;}p->active=0;}}}
