typedef unsigned int u32;
typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "009_gsfunc.h"
#include "dw2_fileptr.h"
typedef GsCoord Coord;
#else
typedef struct Coord {char data[128];void *buffer[2];char tail[8];} Coord;
#endif
typedef union Packet {u32 w[56];u64 d[28];} Packet;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
typedef struct {
    char pad[8];
    void *owner;
    Coord *coords;
    Packet *buffer[2];
    void *motion, *model;
    unsigned short coordinate_count, bone_count;
    char pad24[12];
    Dw2DisplayGeometry geometry;
    char pad2130[16];
    Dw2DisplayFaceMotion faces[4];
    int face_count;
    char pad4[16] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 4)));
    short palette, motion_flags;
    int custom;
} Model;
DW2_DISPLAY_CHECK(PacketSize, sizeof(Packet) == 14 * 16);
DW2_DISPLAY_CHECK(ModelCoordinates, DW2_DISPLAY_AT(Model, coordinate_count, 0x20, 0x38));
DW2_DISPLAY_CHECK(ModelSize, sizeof(Model) == (__SIZEOF_POINTER__ == 8 ? 0x2240 : 0x21dc));
DW2_DISPLAY_CHECK(ModelFaceCount, DW2_DISPLAY_AT(Model, face_count, 0x21c0, 0x2220));
DW2_DISPLAY_CHECK(ModelPalette, DW2_DISPLAY_AT(Model, palette, 0x21d4, 0x2238));
DW2_DISPLAY_CHECK(ModelCustom, DW2_DISPLAY_AT(Model, custom, 0x21d8, 0x223c));
#else
typedef struct {char pad[12];Coord *coords;Packet *buffer[2];void *extra;char pad2[4];unsigned short bones,parts;char pad3[8604];int field8640;char pad4[16];short field8660,field8662;int custom;} Model;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* The on-disc offset remains 32 bits on both native builds. */
typedef struct { int word0, parents_offset; } Block;
#else
typedef struct {int a;int *parents;} Block;
#endif
typedef struct {u64 texture;Block *block;char pad[20];} Data;
extern void *pMemAlign(int,int);
extern void GsInitCoordinate2(Coord*,Coord*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* The unit packet begins with 14 quadwords. The PC submits the texture
   registers directly, then reads the world matrices after that header.
   The PS2 transfer commands are unnecessary in this packet. */
void init_draw_model(Model *model, Data *data)
{
    typedef float WorldMatrix[4][4];
    WorldMatrix *world[2];
    const int *parents = DW2_FILE_PTR(int, data->block, data->block->parents_offset);
    int packed = *parents++;
    int coordinate_count = packed & 0xffff;
    int bone_count = packed >> 16;
    int i;

    /* Ordinary display slots are reused for officers of different sizes.
       set_draw_model fills in the current model's counts and parents. */
    if (!model->custom) {
        coordinate_count = DW2_SLOT_COORDINATES;
        bone_count = DW2_SLOT_BONES;
    }

    model->coords = pMemAlign(16, coordinate_count * (int)sizeof(Coord));
    for (i = 0; i < 2; ++i) {
        int bytes = (int)sizeof(Packet) + coordinate_count * (int)sizeof(WorldMatrix);
        Packet *packet = model->buffer[i] = pMemAlign(16, bytes);
        packet->d[4] = data->texture;
        packet->d[5] = 7;       /* TEX0_2 */
        packet->d[6] = 136;
        packet->d[7] = 67;      /* ALPHA_2 */
        packet->w[16] = packet->w[17] = packet->w[18] = 0;
        packet->w[52] = packet->w[53] = packet->w[54] = packet->w[55] = 0;
        world[i] = (WorldMatrix *)(packet + 1);
    }
    Coord *coords = model->coords;
    for (i = 0; i < coordinate_count; ++i) {
        coords[i].workm[0] = world[0][i];
        coords[i].workm[1] = world[1][i];
    }
    if (model->custom) {
        for (i = 0; i < coordinate_count; ++i) {
            Coord *parent = parents[i] == -1 ? 0 : coords + parents[i];
            GsInitCoordinate2(parent, coords + i);
        }
    }

    model->coordinate_count = coordinate_count;
    model->bone_count = bone_count;
    model->motion_flags = 1;
    model->palette = 0;
    model->motion = 0;
    model->face_count = 0;
}
#else
void init_draw_model(Model *m,Data *d){int *parents=d->block->parents;int count=*parents++;int parts=count>>16,bones=count&65535;int i;Coord *coords;if(!m->custom){parts=43;bones=66;}m->coords=pMemAlign(16,bones*144);for(i=0;i<2;i++){Packet*p=m->buffer[i]=pMemAlign(16,bones*64+224);p->w[0]=0x11000000;p->w[1]=0;p->w[2]=0;p->w[3]=0x50000003;p->d[2]=0x1000000000008002ULL;p->d[3]=14;p->d[4]=d->texture;p->d[5]=7;p->d[6]=136;p->d[7]=67;p->w[16]=0;p->w[17]=0;p->w[18]=0;p->w[19]=((parts*4+9)<<16)|0x6c000004;p->w[52]=0;p->w[53]=0;p->w[54]=0;p->w[55]=0;}coords=m->coords;for(i=0;i<bones;i++){coords[i].buffer[0]=(char*)m->buffer[0]+224+i*64;coords[i].buffer[1]=(char*)m->buffer[1]+224+i*64;}if(m->custom){for(i=0;i<bones;){if(*parents==-1)GsInitCoordinate2(0,coords+i);else GsInitCoordinate2(coords+*parents,coords+i);i++;parents++;}}m->bones=bones;m->parts=parts;m->field8662=1;m->field8660=0;m->extra=0;m->field8640=0;}
#endif
