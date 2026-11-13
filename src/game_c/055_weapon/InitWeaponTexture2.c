#include "055_weapon.h"

void InitWeaponTexture2(int tbp)
{
    int i;
    WeaponModel *model;

    gWeaponTex0 = init_model_texture(&weapon_tim, tbp, 240);
    model = gModelWeapon;
    for (i = WEAPON_MODEL_MAX - 1; i >= 0; i--) {
        model->tex0 = gWeaponTex0;
        model++;
    }
}
