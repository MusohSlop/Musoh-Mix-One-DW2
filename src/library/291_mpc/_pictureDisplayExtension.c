#include "291_mpc.h"

extern int _frame_center_horizontal_offset[3];
extern int _frame_center_vertical_offset[3];

void _pictureDisplayExtension(void)
{
    int n, i;

    if (_progressive_sequence) {
        if (_repeat_first_field)
            n = _top_field_first ? 3 : 2;
        else
            n = 1;
    } else {
        if (_picture_structure != 3)
            n = 1;
        else
            n = _repeat_first_field ? 3 : 2;
    }
    for (i = 0; i < n; i++) {
        _frame_center_horizontal_offset[i] = _nextBit(16);
        _nextBit(1);
        _frame_center_vertical_offset[i] = _nextBit(16);
        _nextBit(1);
    }
}
