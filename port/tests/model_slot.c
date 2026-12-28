/* Slot allocation for a reusable battle model and an explicitly sized
   model. No game files required. Run with check_visibility.sh. */
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../../src/legacy/slot-A/src/slot_A177.c"

static int sizes[3], allocations;

void *pMemAlign(int alignment, int bytes)
{
    assert(alignment == 16 && bytes > 0 && allocations < 3);
    sizes[allocations++] = bytes;
    void *p = aligned_alloc(alignment, bytes);
    assert(p);
    memset(p, 0xcd, bytes);
    return p;
}

static void check_slot(int custom)
{
    struct {
        Block header;
        int pad[3], packed, parents[4];
    } file = { .packed = (3 << 16) | 4, .parents = {-1, 3, 1, 0} };
    file.header.parents_offset = offsetof(__typeof__(file), packed);
    Data data = { .block = &file.header, .texture = 0x1020304050607080ULL };
    Model model;
    memset(&model, 0xcd, sizeof model);
    model.custom = custom;
    allocations = 0;
    init_draw_model(&model, &data);

    int count = custom ? 4 : 66;
    assert(allocations == 3 && sizes[0] == count * sizeof(GsCoord));
    assert(model.coordinate_count == count && model.bone_count == (custom ? 3 : 43));
    assert(model.motion_flags == 1 && !model.motion && !model.palette && !model.face_count);
    if (custom) {
        for (int j = 0; j < count; ++j) {
            int p = file.parents[j];
            assert(model.coords[j].parent == (p < 0 ? NULL : model.coords + p));
            for (int i = 0; i < 16; ++i)
                assert(model.coords[j].matrix[i/4][i%4] == (i%5 == 0));
        }
    }
    for (int i = 0; i < 2; ++i) {
        Packet *packet = model.buffer[i];
        assert(sizes[1+i] == 224 + 64*count);
        assert(packet->d[4] == data.texture && packet->d[5] == 7);
        assert(packet->d[6] == 136 && packet->d[7] == 67);
        assert(!packet->w[16] && !packet->w[17] && !packet->w[18]);
        assert(!packet->w[52] && !packet->w[53] && !packet->w[54] && !packet->w[55]);
        for (int j = 0; j < count; ++j) {
            float (*matrix)[4] = model.coords[j].workm[i];
            assert((char *)matrix == (char *)packet + 224 + 64*j);
            matrix[3][3] = 1;
        }
        free(packet);
    }
    free(model.coords);
}

int main(void)
{
    check_slot(0);
    check_slot(1);
    return 0;
}
