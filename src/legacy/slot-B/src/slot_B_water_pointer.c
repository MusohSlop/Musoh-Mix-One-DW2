typedef unsigned int U32;
typedef struct ElemHeader{unsigned short pad,count;U32 pad2;U32*elements;}ElemHeader;
typedef struct ElemBlock{int size;char pad[28];int count;char pad2[12];}ElemBlock;
typedef struct ElemPart{int count,pad,size;}ElemPart;
void init_pointer2elements(ElemHeader*header,ElemBlock*block){int i,j,k;U32*p=header->elements;for(i=0;i<header->count;i++){int parts=block->count,size=block->size;ElemPart*part=(ElemPart*)(block+1);for(j=0;j<parts;j++){int n=part->count,step=part->size;for(k=0;k<n;k++){*p+=(U32)block;p++;}part=(ElemPart*)((char*)part+step*16);}block=(ElemBlock*)((char*)block+size*16+16);}}
typedef struct UV{float u,v;}UV;
typedef struct WaterFrame{char pad[20];float u,v;int pad2;}WaterFrame;
typedef struct WaterPoints{UV*uv;U32 count;}WaterPoints;
typedef struct WaterState{char pad[8];unsigned short count,pad2;float u,v;WaterPoints*points;int pad3,active;}WaterState;
void renew_water_anim(WaterFrame*frame,WaterState*state){int i,j;unsigned int k;for(i=0;i<3;i++,state++,frame++){if(state->active){WaterPoints*points=state->points;for(j=0;j<state->count;j++,points++){U32 n=points->count;UV*uv=points->uv;for(k=0;k<n;k++,uv++){uv->u+=frame->u-state->u;uv->v+=frame->v-state->v;}}state->u=frame->u;state->v=frame->v;}}}
