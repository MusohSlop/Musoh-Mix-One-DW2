#define OC_REGION_ONLY
#include "047_option.h"
/* Edit-screen message refresh. Self-contained: the option work area is described locally. */
typedef struct {
    int value;
    int previous;
    int handle;
} EditMessage;

typedef struct {
    unsigned char pad0[OC_OFS(0x38e24 + OC_GROW)];
    EditMessage messages[8];    /* 0x38e24 */
    unsigned char pad1[OC_OFS(0x4af14 + OC_GROW) - OC_OFS(0x38e84 + OC_GROW)];
    int enabled[24];            /* 0x4af14 */
} EditOption;

extern EditOption *ocp;
extern int cote_msg_xy[8][2];
extern int OptionEditMessagePutSub(int, int, int, int);

static __inline__ void SetEditEnable(unsigned int id, int value)
{
    if (id < 24)
        ocp->enabled[id] = value;
}

void OptionEditMessagePut(void)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (ocp->messages[i].handle == OC_NO_TEXT || ocp->messages[i].value != ocp->messages[i].previous) {
            ocp->messages[i].handle = OptionEditMessagePutSub(ocp->messages[i].handle, ocp->messages[i].value,
                                                              cote_msg_xy[i][0], cote_msg_xy[i][1]);
            ocp->messages[i].previous = ocp->messages[i].value;
        }
        SetEditEnable(i + 16, 1);
    }
}
