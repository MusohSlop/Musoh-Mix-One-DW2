#include "030_gobcon.h"
#include "ee_macros.h"

typedef struct __attribute__((aligned(16))) { float x, y, z, w; } GVector;
typedef struct { GVector m[4]; } GMatrix;

enum {
    GOBJ_POSITION, GOBJ_ROTATION, GOBJ_VECTOR_30, GOBJ_VECTOR_3C,
    GOBJ_MINIMUM, GOBJ_MAXIMUM, GOBJ_VECTOR_COUNT
};

typedef struct {
    short no;                   /* 0x00 */
    short sno;                  /* 0x02 -1: no Sobject number */
    short sid;                  /* 0x04 */
    short pobj;                 /* 0x06 */
    short pno;                  /* 0x08 -1: no Pobject number */
    short id;                   /* 0x0a */
    unsigned short flags;       /* 0x0c */
    unsigned char pad0e;
    unsigned char b0f, b10, b11, type, sub, b14, b15, b16, b17;  /* 0x0f */
    float vector[GOBJ_VECTOR_COUNT][3];          /* 0x18 through 0x5f */
} GobjRecord;                   /* 0x60 */

typedef struct GobjFileData {
    unsigned int unknown_00;
    unsigned int heap_size;
    unsigned int unknown_08;
    int record_count;
    GobjRecord records[0];
} GobjFileData;

typedef struct {
    struct Gobject *prev, *next;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __INTPTR_TYPE__ pobj;       /* 0x08: the Pobject's number, then its address (SetPobjAddr): pointer-sized */
#else
    int pobj;                   /* 0x08 */
#endif
    unsigned short id;          /* 0x0c */
    short no;                   /* 0x0e */
    unsigned char b0f, b10, b16, b17;   /* 0x10 */
    unsigned char cell_x, cell_z, part_x, part_z; /* 0x14 */
    unsigned char type, sub, b15, b11;  /* 0x18 */
    unsigned int attr;          /* 0x1c */
    GVector pos;                /* 0x20 */
    GVector rot;                /* 0x30 */
    GVector min, max;           /* 0x40 */
    GMatrix matrix;             /* 0x60 */
} GobjBody;

typedef struct {
    struct Pobject *prev, *next;
    unsigned short id;          /* 0x08 */
    unsigned short no;          /* 0x0a */
    unsigned char gx, gz;       /* 0x0c */
    short zero;                 /* 0x0e */
    GVector pos;                /* 0x10 */
    GVector rot;                /* 0x20 */
    GVector min, max;           /* 0x30 */
    GMatrix matrix;             /* 0x50 */
} PobjBody;

typedef struct {
    struct Sobject *prev, *next;
    short sno;                  /* 0x08 */
    short sid;                  /* 0x0a */
    short zero;                 /* 0x0c */
    short no;                   /* 0x0e */
    GVector pos;                /* 0x10 */
    GVector min, max;           /* 0x20 */
} SobjBody;

typedef struct { int sector, sectors, pad[2]; } GobjFile;

extern GobjFile gobjFile[8];
extern unsigned char *pGobjHeap, *pGobjHeapHead;
extern int fragBoxNum, fragPotNum, fragRockNum;
extern void *pFragBoxHead, *pFragPotHead, *pFragRockHead;
extern void *sec_read(int, int);
extern void *malloc(unsigned int);
extern void free(void *);
extern GobjBody *NewGobject(unsigned short);
extern PobjBody *NewPobject(unsigned short);
extern SobjBody *NewSobject(void);
extern void SetBoundingBox(GobjBody *, const GVector *, const GVector *);
extern void SetPobjAddr(void);
extern void *SetfragmentData(unsigned int, unsigned char);
extern unsigned int fptoui(float);
extern void sceVu0RotMatrix(GMatrix *, GMatrix *, GVector *);
extern void sceVu0TransMatrix(GMatrix *, GMatrix *, GVector *);

typedef union {unsigned short value;struct {unsigned short bit0:1,bit1:1,bit2:1,bit3:1,bit4:1,bit5:1,bit6:1,bit7:1,bit8:1,bit9:1,bit10:1,bit11:1,bit12:1,bit13:1,bit14:1,bit15:1;} bits;} GobjFlags;
void OpenGobjectFile(int stage)
{
    GMatrix m;
    GVector v[4];
    GobjRecord *rec;
    const float *point;
    GobjBody *g;
    PobjBody *pb;
    SobjBody *sb;
    unsigned int size;
    int count, i;
    int pno, sno;
    GobjFileData *data;
    short no, snum, sid, pnum, id;
    int pobj;
    unsigned short flags;
    GobjFlags fu;
    int b11, type, b15, b0f, b10;
    int box, pot, rock;
    unsigned char sub, b14, b16;
    struct { unsigned char b16, b17; } record_bytes;
    unsigned int attr, a0, a1, a2, a3, a4;
    int bit2, bit9, bit4;

    pno = 0;
    sno = 0;
    box = 0;
    pot = 0;
    data = sec_read(gobjFile[stage].sector, 1);
    rock = 0;
    size = data->heap_size;
    free(data);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    pGobjHeapHead = malloc(size * (__SIZEOF_POINTER__ == 8 ? 2 : 1));   /* (64-bit: the records are larger, at most twice) */
#else
    pGobjHeapHead = malloc(size);
#endif
    if (pGobjHeapHead == 0)
        return;
    pGobjHeap = pGobjHeapHead;
    data = sec_read(gobjFile[stage].sector, gobjFile[stage].sectors);
    count = data->record_count;
    rec = data->records;
    for (i = 0; i < count; i++) {
        point = rec->vector[GOBJ_POSITION];
        no = rec->no;
        snum = rec->sno;
        sid = rec->sid;
        pobj = rec->pobj;
        b16 = rec->b16;
        pnum = rec->pno;
        fu.value = rec->flags;
        flags = fu.value;
        id = rec->id;
        b0f = rec->b0f;
        b10 = rec->b10;
        b11 = rec->b11;
        type = rec->type;
        sub = rec->sub;
        b14 = rec->b14;
        b15 = rec->b15;
        record_bytes.b16 = b16;
        record_bytes.b17 = rec->b17;
        if (pnum == -1 && snum == -1) {
            if (fu.bits.bit0) {
                rec++;
                continue;
            }
            g = NewGobject(id);
            g->no = no;
            g->pos.x = point[0];
            g->pos.y = point[1];
            g->pos.z = point[2];
            g->pos.w = 1.0f;
            point = rec->vector[GOBJ_ROTATION];
            g->rot.x = point[0];
            g->rot.y = point[1];
            g->rot.z = point[2];
            g->rot.w = 1.0f;
            point = rec->vector[GOBJ_VECTOR_30];
            v[0].x = point[0];
            v[0].y = point[1];
            v[0].z = point[2];
            v[0].w = 1.0f;
            point = rec->vector[GOBJ_VECTOR_3C];
            v[1].x = point[0];
            v[1].y = point[1];
            v[1].z = point[2];
            v[1].w = 1.0f;
            point = rec->vector[GOBJ_MINIMUM];
            v[2].x = point[0];
            v[2].y = point[1];
            v[2].z = point[2];
            v[2].w = 1.0f;
            point = rec->vector[GOBJ_MAXIMUM];
            v[3].x = point[0];
            rec++;
            v[3].y = point[1];
            v[3].z = point[2];
            v[3].w = 1.0f;
            a0 = (((flags >> 1) & 1)) ? 0 : 0x1000;
            bit2 = ((flags >> 2) & 1);
            a1 = a0 | 0x4000;
            if (!bit2)
                a1 = a0;
            bit9 = ((flags >> 9) & 1);
            a2 = a1 | 0x8000;
            if (!bit9)
                a2 = a1;
            a3 = a2 | 0x2000;
            if ((flags >> 3) & 1)
                a3 = a2;
            attr = a3;
            attr |= (b14 & 1) << 4;
            attr |= (b14 & 0xfe) << 6;
            bit4 = ((flags >> 4) & 1);
            g->attr = attr;
            a4 = attr;
            if (bit4)
                a4 |= 0x10000;
            g->attr = a4;
            if (type == 3)
                g->attr = a4 | 0x20000;
            ee_unit_matrix(&m);
            sceVu0RotMatrix(&m, &m, &g->rot);
            sceVu0TransMatrix(&g->matrix, &m, &g->pos);
            SetBoundingBox(g, &v[2], &v[3]);
            g->pobj = pobj;
            g->b11 = b11;
            g->b15 = b15;
            g->type = type;
            g->sub = sub;
            if (bit2 | bit9)
                g->b15 = 0;
            g->b0f = b0f;
            g->b10 = b10;
            g->b16 = record_bytes.b16;
            g->b17 = record_bytes.b17;
            if (type == 4) {
                switch (sub) {
                case 0:
                    box = 1;
                    fragBoxNum++;
                    break;
                case 1:
                    pot = 1;
                    fragPotNum++;
                    break;
                case 2:
                    rock = 1;
                    fragRockNum++;
                    break;
                }
                g->b11 = 100;
                g->attr |= 0x20000;
            }
            if (type == 2 && sub < 2)
                g->attr |= 0x400000;
        } else if (snum == -1) {
            pb = NewPobject(pno++);
            pb->no = pnum;
            pb->pos.x = point[0];
            pb->pos.y = point[1];
            pb->pos.z = point[2];
            pb->pos.w = 1.0f;
            point = rec->vector[GOBJ_ROTATION];
            pb->rot.x = point[0];
            pb->rot.y = point[1];
            pb->rot.z = point[2];
            pb->rot.w = 1.0f;
            point = rec->vector[GOBJ_VECTOR_30];
            v[0].x = point[0];
            v[0].y = point[1];
            v[0].z = point[2];
            v[0].w = 1.0f;
            point = rec->vector[GOBJ_VECTOR_3C];
            v[1].x = point[0];
            v[1].y = point[1];
            v[1].z = point[2];
            v[1].w = 1.0f;
            point = rec->vector[GOBJ_MINIMUM];
            v[2].x = point[0];
            v[2].y = point[1];
            v[2].z = point[2];
            v[2].w = 1.0f;
            pb->zero = 0;
            point = rec->vector[GOBJ_MAXIMUM];
            v[3].x = point[0];
            rec++;
            v[3].y = point[1];
            v[3].z = point[2];
            v[3].w = 1.0f;
            ee_unit_matrix(&m);
            sceVu0RotMatrix(&m, &m, &pb->rot);
            sceVu0TransMatrix(&pb->matrix, &m, &pb->pos);
            ee_copy16(&pb->min, &v[2]);
            ee_copy16(&pb->max, &v[3]);
            pb->gx = fptoui(((pb->pos.x) / (5000.0f)));
            pb->gz = fptoui(((pb->pos.z) / (5000.0f)));
        } else {
            sb = NewSobject();
            sb->no = sno;
            sno += sno < 31;
            sb->sno = snum;
            sb->sid = sid;
            sb->zero = 0;
            sb->pos.x = point[0];
            sb->pos.y = point[1];
            sb->pos.z = point[2];
            sb->pos.w = 1.0f;
            point += 3 * GOBJ_MINIMUM;
            v[2].x = point[0];
            v[2].y = point[1];
            v[2].z = point[2];
            v[2].w = 1.0f;
            point += 3;
            /* The final triplet ends at the next record. */
            rec = (GobjRecord *)(point + 3);
            v[3].x = point[0];
            v[3].y = point[1];
            v[3].z = point[2];
            v[3].w = 1.0f;
            ee_copy16(&sb->min, &v[2]);
            ee_copy16(&sb->max, &v[3]);
        }
    }
    free(data);
    SetPobjAddr();
    if (box)
        pFragBoxHead = SetfragmentData(fragBoxNum, 0);
    if (pot)
        pFragPotHead = SetfragmentData(fragPotNum, 1);
    if (rock)
        pFragRockHead = SetfragmentData(fragRockNum, 2);
}
