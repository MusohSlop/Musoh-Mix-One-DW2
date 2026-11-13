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

class CHumanObj : public CLightModelObj {
public:
    SMotionInfo2 motion2;               /* 0x140 */
    CModelObj rightWeapon;              /* 0x150 */
    CModelObj leftWeapon;               /* 0x290 */
    int field3d0;                       /* 0x3d0 */
    CClothObj *cloth[4];                /* 0x3d4 */
    int clothNum;                       /* 0x3e4 */

    virtual ~CHumanObj();
    CHumanObj(CModelData *body, CModelData *weapon, int material);
};

#endif
