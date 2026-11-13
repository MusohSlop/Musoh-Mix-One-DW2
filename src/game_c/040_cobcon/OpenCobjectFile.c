#include "040_cobcon.h"

void OpenCobjectFile(int stage)
{
    unsigned char *data;
    CobjRecord *record;
    Cobject *c;
    int size, count, i;
    short polygons, id;
    unsigned short flags;
    unsigned char type, kind, number, subtype;

    data = sec_read(cobjFile[stage].sector, 1);
    size = ((int *)data)[2];
    free(data);
    pCobjHeapHead = malloc(size);
    if (pCobjHeapHead == 0)
        return;
    pCobjHeap = pCobjHeapHead;
    data = sec_read(cobjFile[stage].sector, cobjFile[stage].sectors);
    count = ((short *)data)[6];
    record = (CobjRecord *)(data + 16);
    i = 0;
    if (count > 0) do {
        polygons = record->count;
        id = record->id;
        flags = record->flags;
        type = record->type;
        kind = record->kind;
        number = record->number;
        subtype = record->subtype;
        c = NewCobject(subtype);
        if (c == 0) {
            FreeAllCobject();
            free(data);
            SetCobj2MobjConnect();
            return;
        }
        c->type = type;
        c->count = polygons;
        c->flags = flags;
        c->id = id;
        c->state = 0;
        c->kind = kind;
        c->subtype = subtype;
        c->number = number;
        c->position[0] = record->position[0];
        c->position[1] = record->position[1];
        c->position[2] = record->position[2];
        c->position[3] = 1.0f;
        c->rotation[0] = record->rotation[0];
        c->rotation[1] = record->rotation[1];
        c->rotation[2] = record->rotation[2];
        c->rotation[3] = 1.0f;
        record = SetCobjPoly(c, record + 1);
        if (record == 0 || !SetBoundingBox((Object *)c, 1)) {
            free(data);
            FreeAllCobject();
            return;
        }
        i++;
        SetCobj2Others(c);
    } while (i < count);
    free(data);
    SetCobj2MobjConnect();
}
