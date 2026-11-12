#include "ee_macros.h"
#include "029_effect.h"

void set_thunder(Sheet *sheet)
{
    Setsheet_objST(sheet);
    thunder_pos(sheet);
    if (sheet->state[14] < sheet->state[13]) {
        sheet->state[14]++;
    } else {
        sheet->state[14] = 0;
        sheet->state[10]++;
        if (sheet->state[10] >= sheet->state[12]) {
            UnlinkList(sheet);
        }
    }
}
