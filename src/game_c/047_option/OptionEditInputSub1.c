#define OC_REGION_ONLY
#include "047_option.h"
struct Message74{int value,previous,handle;};
struct Option74{unsigned char pad0[OC_OFS(0x38e24 + OC_GROW)];struct Message74 messages[8];unsigned char pad1[16];int selected;};
extern struct Option74 *ocp;
void OptionEditInputSub1(unsigned long long input)
{
    if (input == 256)
        goto set_message_4;
    if (input < 257)
        return;
    if (input == 4096)
        goto set_message_0;
    if (input < 4097) {
        if (input == 1024)
            goto set_message_5;
        if (input < 1025) {
            if (input == 512)
                goto set_message_6;
            return;
        }
        if (input == 2048)
            goto set_message_7;
        return;
    }
    if (input == 16384)
        goto set_message_1;
    if (input < 16385) {
        if (input == 8192)
            goto set_message_3;
        return;
    }
    if (input == 32768)
        goto set_message_2;
    return;

set_message_0:
    ocp->messages[0].value = ocp->selected;
    return;

set_message_1:
    ocp->messages[1].value = ocp->selected;
    return;

set_message_2:
    ocp->messages[2].value = ocp->selected;
    return;

set_message_3:
    ocp->messages[3].value = ocp->selected;
    return;

set_message_7:
    ocp->messages[7].value = ocp->selected;
    return;

set_message_6:
    ocp->messages[6].value = ocp->selected;
    return;

set_message_5:
    ocp->messages[5].value = ocp->selected;
    return;

set_message_4:
    ocp->messages[4].value = ocp->selected;
    return;
}

int OptionEditInputSub2(unsigned long long input){switch(input){case 4096:return ocp->messages[0].value;case 16384:return ocp->messages[1].value;case 32768:return ocp->messages[2].value;case 8192:return ocp->messages[3].value;case 2048:return ocp->messages[7].value;case 512:return ocp->messages[6].value;case 1024:return ocp->messages[5].value;case 256:return ocp->messages[4].value;default:return 0;}}
