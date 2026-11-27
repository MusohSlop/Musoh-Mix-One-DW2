#include "ee_macros.h"
#include "049_item.h"
#include "region.h"
/* France and Germany: the disc data after the European files starts 0xf2c / 0xe44 sectors later. */
#if DW2_REGION == DW2_REGION_FR
#define FRDE_SEC(n) ((n) + 0xf2c)
#elif DW2_REGION == DW2_REGION_DE
#define FRDE_SEC(n) ((n) + 0xe44)
#else
#define FRDE_SEC(n) (n)
#endif
#if DW2_REGION >= DW2_REGION_EU /* include/049_item.h has JP and US only */
#undef ITEM_TIS_SECTOR
#undef ITEM_MODEL_SECTOR
#define ITEM_TIS_SECTOR FRDE_SEC(0xdf6d)
#define ITEM_MODEL_SECTOR FRDE_SEC(0xdecf)
#endif

static void *pgItemModelData = 0;
static ItemBuf gItemBuf[64];

void InitItem(void)
{
    unsigned char textures[512];
    void *file;
    ItemBuf *item;
    int i;

    file = sec_read(ITEM_TIS_SECTOR, 17);
    load_tis_file(file, textures, 64, 30, 176);
    free(file);
    pgItemModelData = sec_read(ITEM_MODEL_SECTOR, ITEM_MODEL_SECTORS);
    init_all_free_object_data(pgItemModelData, textures);
    item = gItemBuf;
    for (i = 0; i < 64; i++) {
        ee_unit_matrix(item->matrix);
        item->pos[0] = 0.0f;
        item->pos[1] = 0.0f;
        item->pos[2] = 0.0f;
        item->pos[3] = 1.0f;
        item->roty = 0.0f;
        item->vy = 0.0f;
        item->active = 0;
        item->timer = 0;
        item->f5e = 0;
        item->holder = 0;
        item->f68 = ITEM_KIND_NONE;
        item->f6c = 0;
        InitShadow(&item->shadow, 20.0f);
        item++;
    }
}
