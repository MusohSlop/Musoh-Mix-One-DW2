#define OC_REGION_ONLY
#include "047_option.h"
struct Option67 {unsigned char pad[OC_OFS(0x38eb4 + OC_GROW)];int selected;};
extern struct Option67 *ocp;
extern int chrsel_udlr[28][4];
void chrsel_move(unsigned direction){switch(direction){case 16:ocp->selected=chrsel_udlr[ocp->selected][0];break;case 64:ocp->selected=chrsel_udlr[ocp->selected][1];break;case 128:ocp->selected=chrsel_udlr[ocp->selected][2];break;case 32:ocp->selected=chrsel_udlr[ocp->selected][3];break;}}
