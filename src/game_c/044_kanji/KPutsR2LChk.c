typedef struct PrintLine {int type,mode;unsigned char tail[72];} PrintLine;
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: 128 24-byte entries at 0x27268; the lines (sp_anim) at 0x2cba0. */
#define R2L_IDS 128
#if DW2_REGION >= DW2_REGION_EU
#define KC_ENTRY 0x48e68
#define KC_GAP 0x90b8
#else
#define KC_ENTRY 0x27268
#define KC_GAP 0x4d38
#endif
typedef struct PrintEntry {int active;int pad;int index;int tail;int unk10,unk14;} PrintEntry;
typedef struct PrintState {unsigned char pad[KC_ENTRY];PrintEntry entry[128];unsigned char pad2[KC_GAP];PrintLine line[1];} PrintState;
#else
#define R2L_IDS 256
typedef struct PrintEntry {int active;int pad;int index;int tail;} PrintEntry;
typedef struct PrintState {unsigned char pad[0x12e80];PrintEntry entry[256];unsigned char pad2[0x3848];PrintLine line[1];} PrintState;
#endif
extern PrintState kc;
#if DW2_REGION >= DW2_REGION_US
#define R2L_INVALID(id) ((id)>=R2L_IDS)return 0;if(!kc.entry[id].active)
#else
#define R2L_INVALID(id) ((id)>=R2L_IDS||!kc.entry[id].active)
#endif
int KPutsR2LChk(unsigned short id){if R2L_INVALID(id)return 0;if(kc.line[kc.entry[id].index].type==1){if(kc.line[kc.entry[id].index].mode==1)return 2;else if(kc.line[kc.entry[id].index].mode==2)return 3;}return 1;}
