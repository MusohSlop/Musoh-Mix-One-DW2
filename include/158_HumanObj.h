#ifndef DW2_158_HUMANOBJ_H
#define DW2_158_HUMANOBJ_H
/* HumanObj.h (TU 158): CHumanObj = CLightModelObj body + two weapon CModelObj + cloth list.
   Offsets from the instructions (GetLeftWeapon 0x290, GetRightWeapon 0x150, cloth 0x3d4). */
#include "178_ModelObj.h"

class CClothObj;

struct SMotionInfo2 {                   /* 0x10 bytes */
    CMotionData *data;
    int first, last, current;
    SMotionInfo2() { data = 0; current = 0; last = 0; first = 0; }
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CHumanObj : public CLightModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    SMotionInfo2 motion2;               /* 0x140 */
    CModelObj rightWeapon;              /* 0x150 */
    CModelObj leftWeapon;               /* 0x290 */
#if __SIZEOF_POINTER__ == 8
    void *field3d0;                     /* 0x4d0 on x86-64: the attached object (CHumanObj::Update reads a pointer
                                           here); zeroed whole, as the PS2 zeroed its 4-byte word */
#else
    int field3d0;                       /* 0x3d0 */
#endif
    CClothObj *cloth[4];                /* 0x3d4 */
    int clothNum;                       /* 0x3e4 */
    int pad3e8[2];                      /* sizeof 0x3f0 (new CHumanObj) */

    virtual ~CHumanObj();
    CHumanObj(CModelData *body, CModelData *weapon, int material);
    void AttachCloth(CClothObj *cloth);
};
#else
class CHumanObj : public CLightModelObj {
public:
    SMotionInfo2 motion2;               /* 0x140 */
    CModelObj rightWeapon;              /* 0x150 */
    CModelObj leftWeapon;               /* 0x290 */
    int field3d0;                       /* 0x3d0 */
    CClothObj *cloth[4];                /* 0x3d4 */
    int clothNum;                       /* 0x3e4 */
    int pad3e8[2];                      /* sizeof 0x3f0 (new CHumanObj) */

    virtual ~CHumanObj();
    CHumanObj(CModelData *body, CModelData *weapon, int material);
    void AttachCloth(CClothObj *cloth);
};
#endif

/* The constructor is inline in HumanObj.h (Scene00 SetupObjects inlines it); the out-of-line
   backup copy (0x2ed390) is built by defining DW2_HUMANOBJ_CTOR_LINKAGE empty. */
#ifndef DW2_HUMANOBJ_CTOR_LINKAGE
#define DW2_HUMANOBJ_CTOR_LINKAGE inline
#endif
DW2_HUMANOBJ_CTOR_LINKAGE CHumanObj::CHumanObj(CModelData *body, CModelData *weapon, int material)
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

#endif
