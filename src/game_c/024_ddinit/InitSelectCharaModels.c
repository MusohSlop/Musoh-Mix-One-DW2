#include "024_ddinit.h"
#include "021_frame.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
#endif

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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (native plan Step 9, 64-bit): the sizes these have in the character select's model and motion files (the
   header's offsets stay offsets, include/dw2_fileptr.h). SelectModelItem is not in a file: it is the model's
   item array (pMemAlign below, Model.parts), whose pointer grows with the build; 16 bytes with 4-byte pointers. */
typedef char dw2_size_SelectMotionFile[sizeof(SelectMotionFile) == 4 ? 1 : -1];
typedef char dw2_size_SelectMotionFrame[sizeof(SelectMotionFrame) == 12 ? 1 : -1];
typedef char dw2_size_SelectModelHeader[sizeof(SelectModelHeader) == 16 ? 1 : -1];
typedef char dw2_size_SelectModelPart[sizeof(SelectModelPart) == 16 ? 1 : -1];
#if __SIZEOF_POINTER__ == 4
typedef char dw2_size_SelectModelItem[sizeof(SelectModelItem) == 16 ? 1 : -1];
#endif
#endif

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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): the header's two words keep their offsets from the header (set_draw_model) */
    part = DW2_FILE_PTR(SelectModelPart, data, data->parts_offset);
#else
    data->offset4 += (u32)data;
    data->parts_offset += (u32)data;
    part = (SelectModelPart *)data->parts_offset;
#endif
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
    MotionEntry *entry = (MotionEntry *)motion->moves;
    int i = 0, n = 84;
    char *base;

    /* FAKEMATCH: the arm is never taken (never is 0 or 1). combine folds its test and jump2 deletes
       the arm; until then its use of count ranks count above i in global-alloc (refs 6, live 43),
       which gives the original's count = t2, i = t3. The original has no such statement. */
    {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        int never = (__INTPTR_TYPE__)frame != 0;
#else
        int never = (int)frame != 0;
#endif
        if (never & 2) {
            motion->flag = count;
        }
    }
    base = frame + (count + 4) / 4 * 16;
    for (; i < n; i++, entry++) {
        int index = entry->param;
        int j;
        const u32 *size;
        frame = base;

        if (index >= count)
            index = 0;
        if (index > 0) {
            j = index;
            size = sizes;
            do {
                frame += *size / 4 * 4;
            /* FAKEMATCH: never-taken arm as above. Its dead backward goto is still there when cc1's
               short-loop pass runs, which pads it with the original's two NOPs; jump2 then deletes
               the arm. The original is the plain loop. */
            again:
                {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    int never = (__INTPTR_TYPE__)frame != 0;
#else
                    int never = (int)frame != 0;
#endif
                    if (never & 2) {
                        entry->param = 0;
                        j = 0;
                        size = 0;
                        goto again;
                    }
                }
                j--;
                size++;
            } while (j != 0);
        }
        if (((SelectMotionFrame *)frame)->set.pad0 == 0)
            frame = base;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC (64-bit): MotionEntry.param keeps the motion set's offset from its entry (set_motion) */
        entry->param = DW2_FILE_OFF(entry, &((SelectMotionFrame *)frame)->set);
#else
        entry->param = (int)&((SelectMotionFrame *)frame)->set;
#endif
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
