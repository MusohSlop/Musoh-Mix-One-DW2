#include "frame_parity.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_SEAT 0x48e28
#define KC_USED 0x51a68
#else
#define KC_SEAT 0x27228
#define KC_USED 0x2c268
#endif
typedef unsigned long long U64;
typedef struct Packet{U64 data[42];}Packet;
typedef struct Entry{unsigned int active,frame,index,pad[1];}Entry;
typedef struct State{unsigned char p[0x100];Packet packet[2][4];unsigned char p2[KC_SEAT-0xb80];Entry entry[4];unsigned char p3[KC_USED-(KC_SEAT+0x40)];unsigned int used[4];}State;
extern State kc;
static __inline__ unsigned int findfree(void){unsigned int i;for(i=0;i<4;i++){if(!kc.used[i])return i;}return 0;}
Packet*SeatspSelect(unsigned int mode,unsigned int id){unsigned int frame=*(unsigned int*)DW2_FRAME_PARITY_ADDR,index;if(id>=4)return &kc.packet[frame][0];index=0;switch(mode){case 0:{unsigned int i,found;kc.entry[id].frame=frame;found=findfree();kc.entry[id].index=found;index=found;kc.used[index]=1;break;}case 1:if(!kc.entry[id].active)return &kc.packet[frame][0];index=kc.entry[id].index;if(frame!=kc.entry[id].frame)__builtin_memcpy(&kc.packet[frame][index],&kc.packet[kc.entry[id].frame][index],sizeof(Packet));kc.entry[id].frame=frame;break;case 2:if(!kc.entry[id].active)return &kc.packet[frame][0];frame=kc.entry[id].frame;index=kc.entry[id].index;break;}return &kc.packet[frame][index];}
#else
typedef unsigned long long U64;
typedef struct Packet{U64 data[42];}Packet;
typedef struct Entry{unsigned int active,frame,index,pad[1];}Entry;
typedef struct State{unsigned char p[0x100];Packet packet[2][4];unsigned char p2[0x122c0];Entry entry[4];unsigned char p3[0x2800];unsigned int used[4];}State;
extern State kc;
static __inline__ unsigned int findfree(void){unsigned int i;for(i=0;i<4;i++){if(!kc.used[i])return i;}return 0;}
Packet*SeatspSelect(unsigned int mode,unsigned int id){unsigned int frame=*(unsigned int*)DW2_FRAME_PARITY_ADDR,index;if(id>=4)return &kc.packet[frame][0];index=0;switch(mode){case 0:{unsigned int i,found;kc.entry[id].frame=frame;found=findfree();kc.entry[id].index=found;index=found;kc.used[index]=1;break;}case 1:if(!kc.entry[id].active)return &kc.packet[frame][0];index=kc.entry[id].index;if(frame!=kc.entry[id].frame)__builtin_memcpy(&kc.packet[frame][index],&kc.packet[kc.entry[id].frame][index],sizeof(Packet));kc.entry[id].frame=frame;break;case 2:if(!kc.entry[id].active)return &kc.packet[frame][0];frame=kc.entry[id].frame;index=kc.entry[id].index;break;}return &kc.packet[frame][index];}
#endif
