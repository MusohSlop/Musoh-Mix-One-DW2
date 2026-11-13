#include "054_charsel.h"

void g_ivector_ADD_gScreen(int *vector);

/* one 9-short record of ss_init_data per stage marker */
#define SS_INIT(n) (&ss_init_data[(n) * 9])

void ss_set_stname_marker_def(int *rect, int index)
{
    rect[0] = SS_INIT(index)[0] + stage_point_data[ssel_buff->current][0];
    rect[1] = (SS_INIT(index)[1] + stage_point_data[ssel_buff->current][1]) / gResV_div;
    rect[2] = SS_INIT(index)[2] + stage_point_data[ssel_buff->current][0];
    rect[3] = (SS_INIT(index)[3] + stage_point_data[ssel_buff->current][1]) / gResV_div;
    g_ivector_ADD_gScreen(rect);
}
