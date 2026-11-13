#include "155_HorseObj.h"

void CHorseObj::Update()
{
    int i;
    HorseVEntry *entry;
    HorsePrev *saved;
    HorseNodeDesc *desc;
    HorseNodeMatrix *node;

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
        node = (HorseNodeMatrix *)(i * 192 + (int)nodes[buffer]);
        sceVu0MulMatrix(node->composed, (float (*)[4])saved, node->world);
        desc = &model->nodes[i];
        if (desc->ref->parent != 0xffff)
            sceVu0MulMatrix(((HorseNodeMatrix *)(i * 192 + (int)nodes[buffer]))->local,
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
