/* HorseObj.h: out-of-line copy of the inline CHorseObj constructor. */
#include "178_ModelObj.h"

/* Current animation of the second motion channel. */
struct SMotionInfo2 {                   /* 0x10 bytes */
    CMotionData *data;
    int first, last, current;
    SMotionInfo2() { current = 0; data = 0; last = 0; first = 0; }
};

class CHorseObj : public CLightModelObj {
public:
    SMotionInfo2 motion2;               /* 0x140 */

    virtual ~CHorseObj();
    CHorseObj(CModelData *data, int material);
};

CHorseObj::CHorseObj(CModelData *data, int material) : CLightModelObj(data, 0, material) {}
