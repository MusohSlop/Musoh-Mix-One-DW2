#include "055_weapon.h"

void InitWeaponModel(void)
{
    int i, size = 0;
    WeaponModel *model;

    InitWeaponTexture();
    for (i = 0; i < WEAPON_MODEL_MAX; i++)
        size += weapon_mdl_sec[i].count << 11;
    model = gModelWeapon;
    model->data = pMemAlign(64, size);
    model++;
    for (i = 0; i < WEAPON_MODEL_MAX - 1; i++) {
        model->data = model[-1].data + (weapon_mdl_sec[i].count << 11);
        model++;
    }
    model = gModelWeapon;
    sec_read_buf(weapon_mdl_sec[0].sector, size / 2048, model->data);
    for (i = 0; i < WEAPON_MODEL_MAX; i++) {
        init_model_data2(model);
        model->unk14 = 0;
        model->tex0 = gWeaponTex0;
        model++;
    }
}
