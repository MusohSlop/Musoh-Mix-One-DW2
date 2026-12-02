#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef struct Frames{unsigned char pad[0xbc0];float*matrix[2];}Frames;
typedef struct Model{unsigned char pad[12];Frames*frames;}Model;
typedef struct Horse{unsigned char pad[0x34];Model*model;struct Horse*horse;unsigned char pad2[4];float matrix[16];unsigned char pad3[0x110];unsigned char displayed;unsigned char pad4[3];int state,pad5;short frame,end;unsigned char pad6[0x50];void*rider;int active,timer;}Horse;
typedef struct Bone{unsigned char pad[0x88];float*parent;}Bone;
typedef struct Display{unsigned char pad[12];Bone*bones;unsigned char pad2[8];Horse*owner;unsigned char tail[0x21c4];}Display;
extern Display*gDData;
void GetOffHorse(Horse*u){Horse*h=u->horse;if(h){if(u->displayed){Display*d=gDData;int i;for(i=0;i<28;i++,d++)if(d->owner==u)break;if(i<28){if(d->bones->parent!=u->matrix){d->bones->parent=u->matrix;if(h->displayed){float*p=h->model->frames->matrix[*(unsigned int*)DW2_FRAME_PARITY_ADDR];u->matrix[4]=p[12];u->matrix[5]=p[13];u->matrix[6]=p[14];}}}}u->horse=0;h->frame=0;h->end=0;h->state=0;h->rider=0;h->timer=0;if(!h->displayed)h->active=0;}}
