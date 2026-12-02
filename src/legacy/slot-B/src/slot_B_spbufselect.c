#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned long long U64;
typedef struct Packet{U64 data[18];}Packet;
typedef struct Entry{unsigned int active,frame,index,pad[3];}Entry;
typedef struct State{unsigned char p[0xd40];Packet packet[2][256];unsigned char p2[0x1140];Entry entry[256];unsigned char p3[16];unsigned int used[256];}State;
extern State kc;
static __inline__ unsigned int findfree(void){unsigned int i;for(i=0;i<256;i++){if(!kc.used[i])return i;}return 0;}
Packet*KspbufSelect(unsigned int mode,unsigned int id){unsigned int frame=*(unsigned int*)DW2_FRAME_PARITY_ADDR,index;if(id>=256)return &kc.packet[frame][0];index=0;switch(mode){case 0:{unsigned int i,found;kc.entry[id].frame=frame;found=findfree();kc.entry[id].index=found;index=found;kc.used[index]=1;break;}case 1:if(!kc.entry[id].active)return &kc.packet[frame][0];index=kc.entry[id].index;if(frame!=kc.entry[id].frame)__builtin_memcpy(&kc.packet[frame][index],&kc.packet[kc.entry[id].frame][index],sizeof(Packet));kc.entry[id].frame=frame;break;case 2:if(!kc.entry[id].active)return &kc.packet[frame][0];frame=kc.entry[id].frame;index=kc.entry[id].index;break;}return &kc.packet[frame][index];}
