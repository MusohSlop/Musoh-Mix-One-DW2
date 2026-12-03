#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_SPRITES 1024
#else
#define KC_SPRITES 544
#endif
typedef struct Packet{unsigned long long q[18];}Packet;
typedef struct Entry{unsigned int active,pad,start,end,unk10,unk14;}Entry;
typedef struct Part{unsigned int active,bank,index,pad,start,end,unk18,unk1c;}Part;
typedef struct State{unsigned char pad[0xd40];Packet packet[2][KC_SPRITES];unsigned char pad2[0x27268-0x27140];Entry entry[128];Part part[KC_SPRITES];}State;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern State kc;extern void*memcpy(void*,const void*,__SIZE_TYPE__);
#else
extern State kc;extern void*memcpy(void*,const void*,unsigned int);
#endif
void KPutsVIFGTCopy(unsigned int id,unsigned int offset,Packet*out){unsigned int i=kc.entry[id].start+offset;memcpy(out,&kc.packet[kc.part[i].bank][kc.part[i].index],144);}
#else
typedef struct Packet{unsigned long long q[18];}Packet;
typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct Part{unsigned int active,bank,index,pad,start,end;}Part;
typedef struct State{unsigned char pad[0xd40];Packet packet[2][256];unsigned char pad2[0x140];Entry entry[256];Part part[256];}State;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern State kc;extern void*memcpy(void*,const void*,__SIZE_TYPE__);
#else
extern State kc;extern void*memcpy(void*,const void*,unsigned int);
#endif
unsigned int KPutsVIFGTCopy(unsigned int id,unsigned int offset,Packet*out){unsigned int i=kc.entry[id].start+offset;memcpy(out,&kc.packet[kc.part[i].bank][kc.part[i].index],144);return kc.part[i].end;}
#endif
