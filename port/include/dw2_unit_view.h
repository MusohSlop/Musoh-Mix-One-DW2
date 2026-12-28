/* PC battle display selection. A fixed world-space allowance projects to
   just a few pixels at the distances exposed by the fog slider. The list
   is made before SetView, so it must also cover one camera step. */
#ifndef DW2_UNIT_VIEW_H
#define DW2_UNIT_VIEW_H
#include "disp_slots.h"
#include "mods.h"

/* Updated once per view on the game thread, in fractions of the half-
   picture. The next field builds its list using this field's camera. */
extern float dw2_unit_band_x, dw2_unit_band_y;
void dw2_unit_view_step(float sx, float sy, float yaw, float pitch);

static __inline__ int dw2_full_crowd(void)
{
    /* Offscreen candidates must never displace a limited slot. */
    return dw2_disp_more && MOD_VALUE(UNIT_PERCENT) == 100;
}

static __inline__ float dw2_unit_limit(float w, float extent, float fraction)
{
    float margin = w * fraction;
    return w + (dw2_full_crowd() && margin > extent ? margin : extent);
}

/* Retain the original extent up close. Allow more for yaw than pitch,
   with a wider release band so a small reversal doesn't recycle a pose. */
static __inline__ float dw2_unit_x(float w, float projection, int resident)
{
    return dw2_unit_limit(w, projection * 0.4375f, dw2_unit_band_x + (resident ? 0.02f : 0));
}

static __inline__ float dw2_unit_y(float w, float projection, int resident)
{
    return dw2_unit_limit(w, projection * 0.6875f, dw2_unit_band_y + (resident ? 0.003f : 0));
}
#endif
