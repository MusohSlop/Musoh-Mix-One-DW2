typedef struct Packet{unsigned long long q[18];}Packet;
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: 544 sprite packets per bank, 128 24-byte entries at 0x27268, 32-byte parts at 0x27e68. */
#define XY_IDS 128
#if DW2_REGION >= DW2_REGION_EU
#define KC_SPRITES 1024
#else
#define KC_SPRITES 544
#endif
typedef struct Entry{unsigned int active,pad,start,end,unk10,unk14;}Entry;
typedef struct Part{unsigned int active,bank,index,pad,start,end,unk18,unk1c;}Part;
typedef struct State{unsigned char pad[0xd40];Packet packet[2][KC_SPRITES];unsigned char pad2[0x128];Entry entry[128];Part part[KC_SPRITES];}State;
#else
#define XY_IDS 256
typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct Part{unsigned int active,bank,index,pad,start,end;}Part;
typedef struct State{unsigned char pad[0xd40];Packet packet[2][256];unsigned char pad2[0x140];Entry entry[256];Part part[256];}State;
#endif
extern State kc;
extern int gScreenX,gScreenY,gResV_div;
void KPutsPlconXYGet(unsigned int id,unsigned int offset,int*x,int*y){if(id<XY_IDS&&kc.entry[id].active){unsigned int i=kc.entry[id].start+offset;if(i<=kc.entry[id].end){unsigned short*p=(unsigned short*)((unsigned char*)&kc.packet[kc.part[i].bank][kc.part[i].index]+0x20);*x=(p[16]>>4)-gScreenX;*y=((p[17]>>4)-gScreenY)*gResV_div;}}}
