typedef unsigned int U32;
typedef struct ElemHeader{unsigned short pad,count;U32 pad2;U32*elements;}ElemHeader;
typedef struct ElemBlock{int size;char pad[28];int count;char pad2[12];}ElemBlock;
typedef struct ElemPart{int count,pad,size;}ElemPart;
void init_pointer2elements(ElemHeader*header,ElemBlock*block){int i,j,k;U32*p=header->elements;for(i=0;i<header->count;i++){int parts=block->count,size=block->size;ElemPart*part=(ElemPart*)(block+1);for(j=0;j<parts;j++){int n=part->count,step=part->size;for(k=0;k<n;k++){*p+=(U32)block;p++;}part=(ElemPart*)((char*)part+step*16);}block=(ElemBlock*)((char*)block+size*16+16);}}
typedef struct UV{float u,v;}UV;
typedef struct WaterFrame{char pad[20];float u,v;int pad2;}WaterFrame;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (64-bit): the stage's water keeps the file's offsets from Stg_wtrp (init_water_object, include/dw2_fileptr.h) */
typedef struct WaterPoints{U32 uv;U32 count;}WaterPoints;
typedef struct WaterState{char pad[8];unsigned short count,pad2;float u,v;U32 points;int pad3,active;}WaterState;
extern char*Stg_wtrp;
void renew_water_anim(WaterFrame*frame,WaterState*state){int i,j;unsigned int k;for(i=0;i<3;i++,state++,frame++){if(state->active){WaterPoints*points=DW2_FILE_PTR(WaterPoints,Stg_wtrp,state->points);for(j=0;j<state->count;j++,points++){U32 n=points->count;UV*uv=DW2_FILE_PTR(UV,Stg_wtrp,points->uv);for(k=0;k<n;k++,uv++){uv->u+=frame->u-state->u;uv->v+=frame->v-state->v;}}state->u=frame->u;state->v=frame->v;}}}
#else
typedef struct WaterPoints{UV*uv;U32 count;}WaterPoints;
typedef struct WaterState{char pad[8];unsigned short count,pad2;float u,v;WaterPoints*points;int pad3,active;}WaterState;
void renew_water_anim(WaterFrame*frame,WaterState*state){int i,j;unsigned int k;for(i=0;i<3;i++,state++,frame++){if(state->active){WaterPoints*points=state->points;for(j=0;j<state->count;j++,points++){U32 n=points->count;UV*uv=points->uv;for(k=0;k<n;k++,uv++){uv->u+=frame->u-state->u;uv->v+=frame->v-state->v;}}state->u=frame->u;state->v=frame->v;}}}
#endif
