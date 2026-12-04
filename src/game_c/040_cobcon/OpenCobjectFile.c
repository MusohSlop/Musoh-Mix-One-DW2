#include "040_cobcon.h"

typedef struct CobjImageHeader {
    unsigned char pad0[8];
    unsigned int heap_size;
    short count;
    unsigned char pad0e[2];
} CobjImageHeader;

void OpenCobjectFile(int stage)
{
    CobjImageHeader *data;
    CobjRecord *record;
    Cobject *c;
    unsigned int size;
    int i, count;
    short polygons, id;
    unsigned short flags;
    unsigned char type, kind, number, subtype;
    float *pos, *rot;

    data = sec_read(cobjFile[stage].sector, 1);
    size = data->heap_size;
    free(data);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    pCobjHeapHead = malloc(size * (__SIZEOF_POINTER__ == 8 ? 2 : 1));   /* (64-bit: the records are larger, at most twice) */
#else
    pCobjHeapHead = malloc(size);
#endif
    if (pCobjHeapHead == 0)
        return;
    pCobjHeap = pCobjHeapHead;
    data = sec_read(cobjFile[stage].sector, cobjFile[stage].sectors);
    count = data->count;
    record = (CobjRecord *)(data + 1);
    i = 0;
    if (count > 0) do {
        polygons = record->count;
        id = record->id;
        flags = record->flags;
        type = record->type;
        kind = record->kind;
        number = record->number;
        subtype = record->subtype;
        pos = record->position;
        c = NewCobject();
        if (c == 0)
            goto fail;
        c->type = type;
        c->count = polygons;
        c->flags = flags;
        c->id = id;
        c->state = 0;
        c->position[0] = pos[0];
        c->position[1] = pos[1];
        c->position[2] = pos[2];
        c->position[3] = 1.0f;
        rot = record->rotation;
        c->rotation[0] = rot[0];
        c->rotation[1] = rot[1];
        c->rotation[2] = rot[2];
        c->rotation[3] = 1.0f;
        c->kind = kind;
        c->number = number;
        c->subtype = subtype;
        record = SetCobjPoly(c, record + 1);
        if (record == 0) {
            free(data);
            FreeAllCobject();
            return;
        }
        if (!SetBoundingBox((Object *)c, 1)) {
            free(data);
            FreeAllCobject();
            return;
        }
        i++;
        SetCobj2Others(c);
    } while (i < count);
    goto done;
fail:
    FreeAllCobject();
done:
    free(data);
    SetCobj2MobjConnect();
}
