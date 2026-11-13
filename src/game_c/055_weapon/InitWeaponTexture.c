#include "055_weapon.h"

void InitWeaponTexture(void)
{
    int i;
    void *data;
    WeaponModel *model;

    gWeaponTex0 = init_model_texture(&weapon_tim, 26, 240);
    model = gModelWeapon;
    for (i = WEAPON_MODEL_MAX - 1; i >= 0; i--) {
        model->tex0 = gWeaponTex0;
        model++;
    }
    gLocusTex0 = init_model_texture(&locus_tim, 29, 246);
    data = sec_read(0xec94, 1);
    gLocusTex0 = load_color(data, 241, gLocusTex0);
    free(data);
    data = sec_read(0xec95, 1);
    load_color(data, 242, gLocusTex0);
    free(data);
    data = sec_read(0xec96, 1);
    load_color(data, 243, gLocusTex0);
    free(data);
    data = sec_read(0xec97, 1);
    load_color(data, 244, gLocusTex0);
    free(data);
    data = sec_read(locus_tim.sector, locus_tim.count);
    load_color(data, 245, gLocusTex0);
    free(data);
}
