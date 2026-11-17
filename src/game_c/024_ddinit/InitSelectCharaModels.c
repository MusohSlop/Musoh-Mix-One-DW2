#include "024_ddinit.h"
#include "021_frame.h"

typedef struct SelectMotionFile {
    int count;
    u32 sizes[0];
} SelectMotionFile;

extern File tim_file_sec[39];
extern void *pMemAlign(int alignment, unsigned int size);
extern u64 load_tim(void *data, int, int, int, int, int);
extern void InitWeaponTexture2(int), InitDispBuffer(Model *), SetMaxDispCnt(int);

static inline void init_select_model(Model *model)
{
    Block *data = model->data;
    Block *part, *out;
    u32 i;

    data->word[1] += (u32)data;
    data->word[2] += (u32)data;
    part = (Block *)data->word[2];
    model->count = part->word[0];
    part++;
    model->parts = pMemAlign(16, model->count * 16);
    out = model->parts;
    for (i = 0; i < model->count; i++, out++) {
        out->word[0] = part->word[0];
        out->word[2] = (u32)(part + 1);
        out->word[1] = part->word[1];
        part += part->word[2];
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
    int i;

    for (i = 0; i < 84; i++, entry++) {
        int index = entry->param;
        int j;
        const u32 *size = sizes;
        frame = base;

        if (index >= count)
            index = 0;
        for (j = 0; j < index; j++)
            frame += size[j] / 4 * 4;
        if (((int *)frame)[1] == 0)
            frame = base;
        entry->param = (int)(frame + 4);
    }
    motion->count = i;
    motion->flag = 1;
}

static inline u64 init_select_texture(File *file, int id, int texture)
{
    void *tim = sec_read(file->sector, file->count);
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
