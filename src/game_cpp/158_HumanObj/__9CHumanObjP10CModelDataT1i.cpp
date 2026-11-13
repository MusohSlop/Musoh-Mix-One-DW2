#include "158_HumanObj.h"

CHumanObj::CHumanObj(CModelData *body, CModelData *weapon, int material)
    : CLightModelObj(body, 0, material), rightWeapon(weapon, 0), leftWeapon(weapon, 0)
{
    field3d0 = 0;
    rightWeapon.SetActive(false);
    rightWeapon.SetVisible(false);
    leftWeapon.SetActive(false);
    leftWeapon.SetVisible(false);
    rightWeapon.GetMatrix().Unit();
    leftWeapon.GetMatrix().Unit();
    for (int i = 0; i < 4; i++)
        cloth[i] = 0;
    clothNum = 0;
}
