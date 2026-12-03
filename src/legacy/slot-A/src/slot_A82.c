#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned char u8;
extern u8 gVif1Packet[64];
extern void*sceVif1PkReserve(void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void init_env_packet(void*,void*,int,int),draw_stage_by_link_base_main(void*,void*);   /* (the stage matrix: 0 here) */
#else
extern void init_env_packet(void*,int,int,int),draw_stage_by_link_base_main(void*,void*);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void draw_stage_by_link_base(void*a,void*b){void*packet=gVif1Packet+DW2_FRAME_PARITY*32;void*p=d2_reserve(packet,76);init_env_packet(p,0,0,0);draw_stage_by_link_base_main(packet,a);p=d2_reserve(packet,76);init_env_packet(p,0,1,0);draw_stage_by_link_base_main(packet,b);}
#else
void draw_stage_by_link_base(void*a,void*b){void*packet=gVif1Packet+DW2_FRAME_PARITY*32;void*p=sceVif1PkReserve(packet,76);init_env_packet(p,0,0,0);draw_stage_by_link_base_main(packet,a);p=sceVif1PkReserve(packet,76);init_env_packet(p,0,1,0);draw_stage_by_link_base_main(packet,b);}
#endif
typedef struct {int count;int pad[3];} Ref;
extern void sceVif1PkRef(void*,void*,int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int dw2_native_ref(void*,const void*,unsigned int);   /* (the stage natives: port/src/native_stage.c) */
void draw_object_packet_VU1(int count,Ref*p,void*packet){int i;for(i=0;i<count;i++){int n=p->count;dw2_native_ref(packet,p+1,n);p=p+n+1;}}
#else
void draw_object_packet_VU1(int count,Ref*p,void*packet){int i;for(i=0;i<count;i++){int n=p->count;sceVif1PkRef(packet,p+1,n,0,0,0);p=p+n+1;}}
#endif
