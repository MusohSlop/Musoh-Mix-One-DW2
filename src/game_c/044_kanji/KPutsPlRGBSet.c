#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_ENTRY 0x48e68
#else
#define KC_ENTRY 0x27268
#endif
typedef unsigned long long U64;
typedef struct PrintEntry {unsigned int active,pad,start,end,unk10,unk14;} PrintEntry;
typedef struct PrintColorState {unsigned char pad[KC_ENTRY];PrintEntry entry[128];} PrintColorState;
typedef struct ColorVertex {unsigned char pad[16];U64 color;} ColorVertex;
typedef struct PrintColorObject {unsigned char pad[0x20];ColorVertex vertex[4];} PrintColorObject;
extern PrintColorState kc;
extern PrintColorObject*KspbufSelect(int,unsigned int);
void KPutsPlRGBSet(unsigned int id,U64 r,U64 g,U64 b){if(id<128&&kc.entry[id].active){unsigned int i=kc.entry[id].start;if(i<=kc.entry[id].end){U64 color=r|(g<<8)|(b<<16)|0x80000000ULL|0x100000000ULL;do{ColorVertex*p=KspbufSelect(1,i)->vertex;p[0].color=color;p[1].color=color;p[2].color=color;p[3].color=color;i++;}while(i<=kc.entry[id].end);}}}
#else
typedef unsigned long long U64;
typedef struct PrintEntry {unsigned int active,pad,start,end;} PrintEntry;
typedef struct PrintColorState {unsigned char pad[0x12e80];PrintEntry entry[256];} PrintColorState;
typedef struct ColorVertex {unsigned char pad[16];U64 color;} ColorVertex;
typedef struct PrintColorObject {unsigned char pad[0x20];ColorVertex vertex[4];} PrintColorObject;
extern PrintColorState kc;
extern PrintColorObject*KspbufSelect(int,unsigned int);
void KPutsPlRGBSet(unsigned int id,U64 r,U64 g,U64 b){if(id<256&&kc.entry[id].active){unsigned int i=kc.entry[id].start;if(i<=kc.entry[id].end){U64 color=r|(g<<8)|(b<<16)|0x80000000ULL|0x100000000ULL;do{ColorVertex*p=KspbufSelect(1,i)->vertex;p[0].color=color;p[1].color=color;p[2].color=color;p[3].color=color;i++;}while(i<=kc.entry[id].end);}}}
#endif
