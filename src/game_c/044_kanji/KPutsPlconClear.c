#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_ENTRY 0x48e68
#define KC_SPRITES 1024
#else
#define KC_ENTRY 0x27268
#define KC_SPRITES 544
#endif
typedef struct Line{unsigned int active,pad,start,end,unk10,unk14;}Line;
typedef struct Sprite{unsigned int active,pad,index,pad2,start,end,unk18,unk1c;}Sprite;
typedef struct Anim{unsigned int active;unsigned char pad[36];}Anim;
typedef struct State{unsigned char pad[KC_ENTRY];Line entry[128];Sprite sprite[KC_SPRITES];unsigned char pad2[16];unsigned int used[KC_SPRITES];unsigned char pad3[0x2cba0-0x2caf8];Anim anim[KC_SPRITES][2];Anim str[256];}State;
extern State kc;
extern void KPutsVifcodeSort(void);
/* The US original keeps a frame and calls KPutsVifcodeSort with jal instead of a tail call:
   the call sat inside a statement loop (a do/while(0) macro); cc1 declines a sibcall while a
   loop nest is open (calls.c stmt_loop_nest_empty). */
#define KPUTS_SORT() do KPutsVifcodeSort(); while (0)
static __inline__ void ptcon(unsigned int id){if(kc.sprite[id].active){kc.used[kc.sprite[id].index]=0;kc.sprite[id].active=0;kc.anim[id][0].active=0;kc.anim[id][1].active=0;}}
void KPutsPlconClear(unsigned int id){if(id<128&&kc.entry[id].active){unsigned int start=kc.entry[id].start,end=kc.entry[id].end;for(;start<=end;start++)ptcon(start);kc.entry[id].active=0;kc.str[id].active=0;KPUTS_SORT();}}
#else
typedef struct Entry {unsigned int active,pad,start,end;} Entry;
typedef struct Anim {unsigned int active;unsigned char pad[36];} Anim;
typedef struct State {unsigned char pad[0x12e80];Entry entry[256];unsigned char pad2[0x8848];Anim anim[256];} State;
extern State kc;
extern void KPutsPtconClear(unsigned int);
void KPutsPlconClear(unsigned int id){if(id<256&&kc.entry[id].active){unsigned int start=kc.entry[id].start,end=kc.entry[id].end;for(;start<=end;start++)KPutsPtconClear(start);kc.entry[id].active=0;kc.anim[id].active=0;}}
#endif
