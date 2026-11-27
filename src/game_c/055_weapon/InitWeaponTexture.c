#include "055_weapon.h"
#include "region.h"

#if DW2_REGION == DW2_REGION_FR
#define LOCUS_SEC 0xf345
#elif DW2_REGION == DW2_REGION_DE
#define LOCUS_SEC 0xf25d
#elif DW2_REGION >= DW2_REGION_EU
#define LOCUS_SEC 0xe419
#elif DW2_REGION >= DW2_REGION_US
#define LOCUS_SEC 0xebb0
#else
#define LOCUS_SEC 0xec94
#endif

void InitWeaponTexture(void)
{
    int i;
    void *data;
    WeaponModel *model;

    gWeaponTex0 = init_model_texture(&weapon_tim, 26, 240);
    model = gModelWeapon;
    for (i = WEAPON_MODEL_MAX - 1; i >= 0; i--, model++) {
        model->tex0 = gWeaponTex0;
    }
    gLocusTex0 = init_model_texture(&locus_tim, 29, 246);
    data = sec_read(LOCUS_SEC, 1);
    gLocusTex0 = load_color(data, 241, gLocusTex0);
    free(data);
    data = sec_read(LOCUS_SEC + 1, 1);
    load_color(data, 242, gLocusTex0);
    free(data);
    data = sec_read(LOCUS_SEC + 2, 1);
    load_color(data, 243, gLocusTex0);
    free(data);
    data = sec_read(LOCUS_SEC + 3, 1);
    load_color(data, 244, gLocusTex0);
    free(data);
    data = sec_read(locus_tim.sector, locus_tim.count);
    load_color(data, 245, gLocusTex0);
    free(data);
}
