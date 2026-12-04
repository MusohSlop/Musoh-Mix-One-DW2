typedef unsigned int u32;
typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Coord { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char data[128];void *buffer[2];char tail[0]; void *dw2_p88; char dw2_tail_8c[4];} Coord;
#else
typedef struct Coord {char data[128];void *buffer[2];char tail[8];} Coord;
#endif
typedef union Packet {u32 w[56];u64 d[28];} Packet;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[8]; void *dw2_p8;Coord *coords;Packet *buffer[2];void *extra;char pad2[0]; void *dw2_p1c;unsigned short bones,parts;char pad3[12]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad3_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad3_3b0[3760]; void *dw2_p1260[2]; char dw2_pad3_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad3_1270[3760]; void *dw2_p2120[2]; char dw2_pad3_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad3_2130[24]; void *dw2_p2148; char dw2_pad3_214c[28]; void *dw2_p2168; char dw2_pad3_216c[28]; void *dw2_p2188; char dw2_pad3_218c[28]; void *dw2_p21a8; char dw2_pad3_21ac[20];char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); int field8640;char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char pad4[16];short field8660,field8662;int custom;} Model;
#else
typedef struct {char pad[12];Coord *coords;Packet *buffer[2];void *extra;char pad2[4];unsigned short bones,parts;char pad3[8604];int field8640;char pad4[16];short field8660,field8662;int custom;} Model;
#endif
typedef struct {int a;int *parents;} Block;
typedef struct {u64 texture;Block *block;char pad[20];} Data;
extern void *pMemAlign(int,int);
extern void GsInitCoordinate2(Coord*,Coord*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void init_draw_model(Model *m,Data *d){int *parents=(int*)((char*)d->block+((int*)d->block)[1]);/* PC (64-bit): the model header's second word keeps its offset from the header (include/dw2_fileptr.h) */int count=*parents++;int parts=count>>16,bones=count&65535;int i;Coord *coords;if(!m->custom){parts=43;bones=66;}m->coords=pMemAlign(16,bones*(int)sizeof(Coord));for(i=0;i<2;i++){Packet*p=m->buffer[i]=pMemAlign(16,bones*64+224);p->d[4]=d->texture;p->d[5]=7;p->d[6]=136;p->d[7]=67;p->w[16]=0;p->w[17]=0;p->w[18]=0;p->w[52]=0;p->w[53]=0;p->w[54]=0;p->w[55]=0;}coords=m->coords;for(i=0;i<bones;i++){coords[i].buffer[0]=(char*)m->buffer[0]+224+i*64;coords[i].buffer[1]=(char*)m->buffer[1]+224+i*64;}if(m->custom){for(i=0;i<bones;){if(*parents==-1)GsInitCoordinate2(0,coords+i);else GsInitCoordinate2(coords+*parents,coords+i);i++;parents++;}}m->bones=bones;m->parts=parts;m->field8662=1;m->field8660=0;m->extra=0;m->field8640=0;}
/* (PC: the unit's packet without its FLUSH and DIRECT, the A+D GIF tag and the bones' UNPACK: port/src/native_model.c
   reads its pairs from quadword 2 and its matrices by place) */
#else
void init_draw_model(Model *m,Data *d){int *parents=d->block->parents;int count=*parents++;int parts=count>>16,bones=count&65535;int i;Coord *coords;if(!m->custom){parts=43;bones=66;}m->coords=pMemAlign(16,bones*144);for(i=0;i<2;i++){Packet*p=m->buffer[i]=pMemAlign(16,bones*64+224);p->w[0]=0x11000000;p->w[1]=0;p->w[2]=0;p->w[3]=0x50000003;p->d[2]=0x1000000000008002ULL;p->d[3]=14;p->d[4]=d->texture;p->d[5]=7;p->d[6]=136;p->d[7]=67;p->w[16]=0;p->w[17]=0;p->w[18]=0;p->w[19]=((parts*4+9)<<16)|0x6c000004;p->w[52]=0;p->w[53]=0;p->w[54]=0;p->w[55]=0;}coords=m->coords;for(i=0;i<bones;i++){coords[i].buffer[0]=(char*)m->buffer[0]+224+i*64;coords[i].buffer[1]=(char*)m->buffer[1]+224+i*64;}if(m->custom){for(i=0;i<bones;){if(*parents==-1)GsInitCoordinate2(0,coords+i);else GsInitCoordinate2(coords+*parents,coords+i);i++;parents++;}}m->bones=bones;m->parts=parts;m->field8662=1;m->field8660=0;m->extra=0;m->field8640=0;}
#endif
