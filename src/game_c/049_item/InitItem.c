#include "ee_macros.h"
#include "049_item.h"

static void *pgItemModelData = 0;
static ItemBuf gItemBuf[64];

void InitItem(void)
{
    unsigned char textures[512];
    void *file;
    ItemBuf *item;
    int i;

    file = sec_read(0xe7f0, 17);
    load_tis_file(file, textures, 64, 30, 176);
    free(file);
    pgItemModelData = sec_read(0xe756, 154);
    init_all_free_object_data(pgItemModelData, textures);
    item = gItemBuf;
    for (i = 0; i < 64; i++) {
        ee_unit_matrix(item->matrix);
        item->f40 = 0;
        item->f44 = 0;
        item->f48 = 0;
        item->scale = 1.0f;
        item->f50 = 0;
        item->f54 = 0;
        item->f60 = 0;
        item->f5c = 0;
        item->f5e = 0;
        item->f64 = 0;
        item->f68 = 24;
        item->f6c = 0;
        InitShadow(&item->shadow, 20.0f);
        item++;
    }
}
