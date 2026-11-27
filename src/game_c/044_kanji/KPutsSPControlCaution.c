#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_SPR 0x49a68
#define KC_SPRITES 1024
#define KC_SP_EN 0x52b1c
#else
#define KC_SPR 0x27e68
#define KC_SPRITES 544
#define KC_SP_EN 0x2cb9c
#endif
typedef unsigned long long U64;
typedef struct Anim{int active,mode,pad[6],time,counter;}Anim;
typedef struct Entry{int active,frame,index,color,pad[4];}Entry;
typedef struct State{unsigned char pad[KC_SPR];Entry entry[KC_SPRITES];unsigned char pad2[KC_SP_EN-(KC_SPR+KC_SPRITES*32)];int enabled;Anim anim[256][2];}State;
typedef struct RGB{unsigned int r,g,b;}RGB;
typedef struct Packet{unsigned char pad[0x20];U64 vertex[12];}Packet;
extern State kc;extern RGB grd_rgb[16];extern Packet*KspbufSelect(int,int);extern int Kajyuu(int,int,int,int);extern void KPutsSetRGBAll(U64*,int);
static __inline__ U64 color(U64 r,U64 b,U64 g,U64 a){return r|(g<<8)|(b<<16)|(a<<24)|0x100000000ULL;}
void KPutsSPControlCaution(int id){Anim*p=&kc.anim[id][1];U64*v;if(kc.enabled&&p->active){v=KspbufSelect(1,id)->vertex;switch(p->mode){case 4:{int phase=p->counter%61,t,r,g,b,idcolor;if(phase<=30)t=phase;else t=60-phase;idcolor=kc.entry[id].color;r=Kajyuu(128,30-t,grd_rgb[idcolor].r,t);g=Kajyuu(128,30-t,grd_rgb[idcolor].g,t);b=Kajyuu(128,30-t,grd_rgb[idcolor].b,t);v[5]=v[2]=color(r,b,g,128);r=Kajyuu(grd_rgb[idcolor].r,30-t,128,t);g=Kajyuu(grd_rgb[idcolor].g,30-t,128,t);b=Kajyuu(grd_rgb[idcolor].b,30-t,128,t);v[11]=v[8]=color(r,b,g,128);break;}case 5:KPutsSetRGBAll(v,kc.entry[id].color);p->active=0;break;}p->counter++;}}
#else
typedef unsigned long long U64;
typedef struct Anim{int active,mode,pad[6],time,counter;}Anim;
typedef struct Entry{int active,frame,index,color,pad[2];}Entry;
typedef struct State{unsigned char pad[0x13e80];Entry entry[256];unsigned char pad2[0x2044];int enabled;Anim anim[256][2];}State;
typedef struct RGB{unsigned int r,g,b;}RGB;
typedef struct Packet{unsigned char pad[0x20];U64 vertex[12];}Packet;
extern State kc;extern RGB grd_rgb[16];extern Packet*KspbufSelect(int,int);extern int Kajyuu(int,int,int,int);extern void KPutsSetRGBAll(U64*,int);
static __inline__ U64 color(U64 r,U64 b,U64 g,U64 a){return r|(g<<8)|(b<<16)|(a<<24)|0x100000000ULL;}
void KPutsSPControlCaution(int id){Anim*p=&kc.anim[id][1];U64*v;if(kc.enabled&&p->active){v=KspbufSelect(1,id)->vertex;switch(p->mode){case 4:{int phase=p->counter%61,t,r,g,b,idcolor;if(phase<=30)t=phase;else t=60-phase;idcolor=kc.entry[id].color;r=Kajyuu(128,30-t,grd_rgb[idcolor].r,t);g=Kajyuu(128,30-t,grd_rgb[idcolor].g,t);b=Kajyuu(128,30-t,grd_rgb[idcolor].b,t);v[5]=v[2]=color(r,b,g,128);r=Kajyuu(grd_rgb[idcolor].r,30-t,128,t);g=Kajyuu(grd_rgb[idcolor].g,30-t,128,t);b=Kajyuu(grd_rgb[idcolor].b,30-t,128,t);v[11]=v[8]=color(r,b,g,128);break;}case 5:KPutsSetRGBAll(v,kc.entry[id].color);p->active=0;break;}p->counter++;}}
#endif
