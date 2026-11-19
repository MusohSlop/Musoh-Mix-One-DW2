#include "024_ddinit.h"
#include "021_frame.h"

typedef struct SelectMotionFile {
    int count;
    u32 sizes[0];
} SelectMotionFile;

typedef struct SelectMotionFrame {
    u32 header;
    MotionSet set;
} SelectMotionFrame;

typedef struct SelectModelHeader {
    u32 word0, offset4, parts_offset, reserved;
} SelectModelHeader;

typedef struct SelectModelPart {
    u32 word0, word1, blocks, reserved;
} SelectModelPart;

typedef struct SelectModelItem {
    u32 word0, word1;
    void *data;
    u32 reserved;
} SelectModelItem;

extern File tim_file_sec[39];
extern void *pMemAlign(int alignment, unsigned int size);
extern u64 load_tim(u32 *data, unsigned short x, unsigned short y,
                    int flags, int clut, int skip);
extern void InitWeaponTexture2(int), InitDispBuffer(Model *), SetMaxDispCnt(int);

static inline void init_select_model(Model *model)
{
    SelectModelHeader *data = (SelectModelHeader *)model->data;
    SelectModelPart *part;
    SelectModelItem *out;
    u32 i;

    data->offset4 += (u32)data;
    data->parts_offset += (u32)data;
    part = (SelectModelPart *)data->parts_offset;
    model->count = part->word0;
    part++;
    model->parts = pMemAlign(16, model->count * sizeof(*out));
    out = (SelectModelItem *)model->parts;
    for (i = 0; i < model->count; i++, out++) {
        out->word0 = part->word0;
        out->data = part + 1;
        out->word1 = part->word1;
        part += part->blocks;
    }
}

static inline void init_select_motion(Motion *motion)
{
    char *frame = motion->data;
    SelectMotionFile *file = (SelectMotionFile *)frame;
    int count = file->count;
    const u32 *sizes = file->sizes;
    char *base = frame + (count + 4) / 4 * 16;
    MotionEntry *entry = (MotionEntry *)motion->moves;
    int i, n = 84;

    for (i = 0; i < n; i++, entry++) {
        int index = entry->param;
        int j;
        const u32 *size = sizes;
        frame = base;

        if (index >= count)
            index = 0;
        for (j = 0; j < index; j++)
            frame += size[j] / 4 * 4;
        if (((SelectMotionFrame *)frame)->set.pad0 == 0)
            frame = base;
        entry->param = (int)&((SelectMotionFrame *)frame)->set;
    }
    motion->count = i;
    motion->flag = 1;
}

static inline u64 init_select_texture(File *file, int id, int texture)
{
    u32 *tim = sec_read(file->sector, file->count);
    u64 tex = load_tim(tim, 0, 0, id, texture, 0);
    free(tim);
    return tex;
}

void InitSelectCharaModels(void)
{
    Model *model = gModelData;
    File *file = tim_file_sec;
    int i, texture = 360;

    for (i = 0; i < 28; i++, model++, file++) {
        init_select_model(model);
        model->texture = init_select_texture(file, i + 3, texture);
        texture += 4;
    }
    InitWeaponTexture2(31);
    init_select_motion(gMotionData);
    InitDispBuffer(gModelData);
    SetMaxDispCnt(28);
}
