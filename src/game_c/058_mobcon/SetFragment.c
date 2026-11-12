#include "ee_macros.h"

typedef struct FragmentVector { float v[4]; } FragmentVector __attribute__((aligned(16)));
typedef struct FragmentModel {
    unsigned char prefix[26], alpha, pad1b;
    unsigned int flags;
    FragmentVector position, rotation, minimum, maximum;
} FragmentModel;
typedef struct Fragment {
    FragmentModel *model;
    unsigned char pad4, table, active, generation, index;
    unsigned char tail[55];
} Fragment;

extern void *memset(void *, int, unsigned);
extern void SetTableState(int, int);
extern void ResetGobjPos(FragmentModel *);

void SetFragment(Fragment *fragments, int count, const FragmentVector *base,
                 const FragmentVector *positions, int stride, int index)
{
    FragmentVector bounds = {{20.0f, 20.0f, 20.0f, 1.0f}}, rotation;

    memset(&rotation, 0, 16);
    if (fragments) {
        fragments += index;
        if (count > 0) {
            const FragmentVector *cursor = positions;
            int remaining = count;
            do {
                FragmentModel *model = fragments->model;
                if (!fragments->active) {
                    fragments->active = 1;
                    fragments->generation++;
                    fragments->index = index;
                    SetTableState(fragments->table, index);
                    model->alpha = 128;
                    model->flags &= ~0x20000U;
                    ee_vadd_xyzw(&model->position, cursor, base);
                    ee_copy16(&model->rotation, &rotation);
                    ee_copy16(&model->minimum, base);
                    ee_copy16(&model->maximum, base);
                    ee_vadd_xyzw(&model->maximum, &model->maximum, &bounds);
                    ee_vsub_xyzw(&model->minimum, &model->minimum, &bounds);
                    ResetGobjPos(model);
                }
                cursor++;
                fragments += stride;
            } while (--remaining);
        }
    }
}
