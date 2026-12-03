#include "155_HorseObj.h"

static inline float (*NodeMatrix(HorseNodeMatrix *buffer, int index, int which))[4]
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __INTPTR_TYPE__ address = index * 192 + (__INTPTR_TYPE__)buffer;
#else
    int address = index * 192 + (int)buffer;
#endif
    address += which * 64;
    return (float (*)[4])address;
}

void CHorseObj::Update()
{
    int i;
    HorseVEntry *entry;
    HorsePrev *saved;
    HorseNodeDesc *desc;

    if (active == 0)
        return;
    buffer ^= 1;
    SetPrevMatrix__13CBaseModelObj(this);
    entry = &vtable[10];
    entry->func((char *)this + entry->delta, motion_a->data->frame[frame_a]);
    entry = &vtable[9];
    entry->func((char *)this + entry->delta, motion_b->data->frame[frame_b]);
    saved = &prev[buffer];
    saved->root = root;
    for (i = 0; i < model->header->node_count; i++) {
        sceVu0MulMatrix(NodeMatrix(nodes[buffer], i, 2), (float (*)[4])saved, NodeMatrix(nodes[buffer], i, 0));
        desc = &model->nodes[i];
        if (desc->ref->parent != 0xffff)
            sceVu0MulMatrix(NodeMatrix(nodes[buffer], i, 1),
                            nodes[buffer][desc->ref->parent].world, desc->local);
    }
    frame_a++;
    if (end_a < frame_a)
        frame_a = loop_a;
    frame_b++;
    if (end_b < frame_b)
        frame_b = loop_b;
    UpdateEnvelope__14CLightModelObj(this);
}
