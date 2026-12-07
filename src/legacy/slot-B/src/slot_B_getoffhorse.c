#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Frames{unsigned char pad[__SIZEOF_POINTER__ == 8 ? 0xd00 : 0xbc0];float*matrix[2];}Frames;   /* (64-bit: GsCoord 0xa0 bytes: coord[20].workm) */
#else
typedef struct Frames{unsigned char pad[0xbc0];float*matrix[2];}Frames;
#endif
typedef struct Model{unsigned char pad[12];Frames*frames;}Model;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 034_horse.h HorseInfo (a frame: its pointers from 0x20, the local matrices 16-aligned) */
typedef struct Horse{unsigned char pad[0x20];void *dw2_p20[5];Model*model;struct Horse*horse;unsigned char pad2[4];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float matrix[16];unsigned char pad3[0x40];void *dw2_pc0[3];unsigned char dw2_pcc[4];char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pd0[0xc0];unsigned char displayed;unsigned char pad4[3];int state,pad5;short frame,end;unsigned char pad6[0xc];void *dw2_p1ac;unsigned char dw2_pad1b0[0x1c];void *dw2_p1cc;unsigned char dw2_pad1d0[0x20];void*rider;int active,timer;}Horse;
#else
typedef struct Horse{unsigned char pad[0x34];Model*model;struct Horse*horse;unsigned char pad2[4];float matrix[16];unsigned char pad3[0x110];unsigned char displayed;unsigned char pad4[3];int state,pad5;short frame,end;unsigned char pad6[0x50];void*rider;int active,timer;}Horse;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Bone{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[128]; void *dw2_p80[2];float*parent;}Bone;
#else
typedef struct Bone{unsigned char pad[0x88];float*parent;}Bone;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Display{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[8]; void *dw2_p8;Bone*bones;unsigned char pad2[0]; void *dw2_p10[2];Horse*owner;unsigned char tail[0]; void *dw2_p1c; unsigned char dw2_tail_20[16]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_tail_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_tail_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_2130[24]; void *dw2_p2148; unsigned char dw2_tail_214c[28]; void *dw2_p2168; unsigned char dw2_tail_216c[28]; void *dw2_p2188; unsigned char dw2_tail_218c[28]; void *dw2_p21a8; unsigned char dw2_tail_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_tail_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_tail_21c4[28];}Display;
#else
typedef struct Display{unsigned char pad[12];Bone*bones;unsigned char pad2[8];Horse*owner;unsigned char tail[0x21c4];}Display;
#endif
extern Display*gDData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "disp_slots.h"     /* PC: DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN) */
#else
#define DISP_UNITS 28
#define DISP_SLOTS 56
#endif
void GetOffHorse(Horse*u){Horse*h=u->horse;if(h){if(u->displayed){Display*d=gDData;int i;for(i=0;i<DISP_UNITS;i++,d++)if(d->owner==u)break;if(i<DISP_UNITS){if(d->bones->parent!=u->matrix){d->bones->parent=u->matrix;if(h->displayed){float*p=h->model->frames->matrix[*(unsigned int*)DW2_FRAME_PARITY_ADDR];u->matrix[4]=p[12];u->matrix[5]=p[13];u->matrix[6]=p[14];}}}}u->horse=0;h->frame=0;h->end=0;h->state=0;h->rider=0;h->timer=0;if(!h->displayed)h->active=0;}}
