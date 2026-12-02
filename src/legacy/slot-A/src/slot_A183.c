#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef unsigned int u128 __attribute__((mode(TI)));typedef unsigned long long u64;typedef union {u128 q;u64 l[2];unsigned int w[4];} Quad;
typedef struct {int a,b;unsigned int *last;int d;Quad *start;} PacketInfo;
typedef struct {char pad[56];Quad *packets;int count;} Cell;
typedef struct Link {Cell *cell;int type;struct Link *next;float x,z;} Link;
extern PacketInfo Pinf;extern int Blk_num;extern Quad*sceVif1PkReserve(void*,int);extern void draw_one_cell(Cell*,float*,void*,int),sceVif1PkRef(void*,void*,int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* the batch handed to the natives as the program reads it (draw_one_cell writes the cells so with the stage drawn
   natively; port/src/native_stage.c) */
extern int dw2_native_on(const char*);extern void dw2_native_cell_image(void*,void*);
static __inline__ void flush_blocks(void*packet){if(Blk_num){Quad*p=Pinf.start;Quad*end=d2_reserve(packet,4);int size=end-p;Pinf.last[20]|=0x8000;if(dw2_native_on("stage")){p[2].q=(u128){0};p[2].w[0]=Blk_num;end->q=(u128){0};Blk_num=0;dw2_native_cell_image(p,end);return;}p->q=(u128){0};p->w[0]=size|0x10000000;p->w[3]=0x01000404;p++;p->q=(u128){0};p->w[3]=0x6c018000;p++;p->q=(u128){0};p->w[0]=Blk_num;end->q=(u128){0};end->w[0]=0x17000000;Blk_num=0;}}
#else
static __inline__ void flush_blocks(void*packet){if(Blk_num){Quad*p=Pinf.start;Quad*end=sceVif1PkReserve(packet,4);int size=end-p;Pinf.last[20]|=0x8000;p->q=(u128){0};p->w[0]=size|0x10000000;p->w[3]=0x01000404;p++;p->q=(u128){0};p->w[3]=0x6c018000;p++;p->q=(u128){0};p->w[0]=Blk_num;end->q=(u128){0};end->w[0]=0x17000000;Blk_num=0;}}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* the cells' blocks drawn without the vector unit (port/src/native_stage.c) */
extern int dw2_native_ref(void*,const void*,unsigned int);
void draw_stage_by_link_base_main(void*packet,Link*link){float position[4];position[3]=1.0f;Blk_num=0;Pinf.a=0;Pinf.b=0;while(link){if(link->type==1){position[0]=link->x;position[2]=link->z;draw_one_cell(link->cell,position,packet,0);}else if(link->type==2){int i,count;Quad*p;flush_blocks(packet);p=link->cell->packets;count=link->cell->count;for(i=0;i<count;i++){int size=p->w[0];dw2_native_ref(packet,p+1,size);{Quad*next=p+size;p=next+1;}}}link=link->next;}flush_blocks(packet);}
#else
void draw_stage_by_link_base_main(void*packet,Link*link){float position[4];position[3]=1.0f;Blk_num=0;Pinf.a=0;Pinf.b=0;while(link){if(link->type==1){position[0]=link->x;position[2]=link->z;draw_one_cell(link->cell,position,packet,0);}else if(link->type==2){int i,count;Quad*p;flush_blocks(packet);p=link->cell->packets;count=link->cell->count;for(i=0;i<count;i++){int size=p->w[0];sceVif1PkRef(packet,p+1,size,0,0,0);{Quad*next=p+size;p=next+1;}}}link=link->next;}flush_blocks(packet);}
#endif
