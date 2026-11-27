#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_ENTRY 0x48e68
#else
#define KC_ENTRY 0x27268
#endif
typedef unsigned long long U64;
typedef struct PrintEntry {unsigned int active,pad,start,end,unk10,unk14;} PrintEntry;
typedef struct PrintAlphaState {unsigned char pad[KC_ENTRY];PrintEntry entry[128];} PrintAlphaState;
typedef struct AlphaVertex {U64 pad,blend,color;} AlphaVertex;
typedef struct PrintAlphaObject {unsigned char pad[0x20];AlphaVertex vertex[4];} PrintAlphaObject;
extern PrintAlphaState kc;
extern PrintAlphaObject*KspbufSelect(int,unsigned int);
void KPutsPlAlphaSet(unsigned int id,unsigned int mode,int alpha){if(id<128&&kc.entry[id].active){unsigned int i=kc.entry[id].start;if(i<=kc.entry[id].end){U64 blend=((U64)mode<<6)|0x31c;U64 a=(int)((unsigned int)alpha<<24);do{AlphaVertex*p=KspbufSelect(1,i)->vertex;U64 c0=(p[0].color&0xffffffff00ffffffULL)|a,c1=(p[1].color&0xffffffff00ffffffULL)|a,c2=(p[2].color&0xffffffff00ffffffULL)|a,c3=(p[3].color&0xffffffff00ffffffULL)|a;p[3].color=c3;p[0].color=c0;p[1].color=c1;p[2].color=c2;p[0].blend=blend;i++;}while(i<=kc.entry[id].end);}}}
#else
typedef unsigned long long U64;
typedef struct PrintEntry {unsigned int active,pad,start,end;} PrintEntry;
typedef struct PrintAlphaState {unsigned char pad[0x12e80];PrintEntry entry[256];} PrintAlphaState;
typedef struct AlphaVertex {U64 pad,blend,color;} AlphaVertex;
typedef struct PrintAlphaObject {unsigned char pad[0x20];AlphaVertex vertex[4];} PrintAlphaObject;
extern PrintAlphaState kc;
extern PrintAlphaObject*KspbufSelect(int,unsigned int);
void KPutsPlAlphaSet(unsigned int id,unsigned int mode,int alpha){if(id<256&&kc.entry[id].active){unsigned int i=kc.entry[id].start;if(i<=kc.entry[id].end){U64 blend=((U64)mode<<6)|0x31c;U64 a=(int)((unsigned int)alpha<<24);do{AlphaVertex*p=KspbufSelect(1,i)->vertex;U64 c0=(p[0].color&0xffffffff00ffffffULL)|a,c1=(p[1].color&0xffffffff00ffffffULL)|a,c2=(p[2].color&0xffffffff00ffffffULL)|a,c3=(p[3].color&0xffffffff00ffffffULL)|a;p[3].color=c3;p[0].color=c0;p[1].color=c1;p[2].color=c2;p[0].blend=blend;i++;}while(i<=kc.entry[id].end);}}}
#endif
