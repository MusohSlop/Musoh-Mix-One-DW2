#include "055_weapon.h"

void InitWeaponModel(void)
{
    int i, size = 0;
    SectorInfo *sec;
    WeaponModel *model;

    InitWeaponTexture();
    sec = weapon_mdl_sec;
    for (i = WEAPON_MODEL_MAX - 1; i >= 0; i--) {
        size += sec->count << 11;
        sec++;
    }
    gModelWeapon[0].data = pMemAlign(64, size);
    model = &gModelWeapon[1];
    sec = weapon_mdl_sec;
    for (i = WEAPON_MODEL_MAX - 2; i >= 0; i--) {
        model->data = model[-1].data + (sec->count << 11);
        sec++;
        model++;
    }
    model = gModelWeapon;
    sec_read_buf(weapon_mdl_sec[0].sector, size / 2048, model->data);
    for (i = WEAPON_MODEL_MAX - 1; i >= 0; i--) {
        init_model_data2(model);
        model->unk14 = 0;
        model->tex0 = gWeaponTex0;
        model++;
    }
}
