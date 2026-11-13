#include "020_stage.h"

void calc_fog_fab(void)
{
    Fog_inf.base = ((Fog_inf.zmin - Fog_inf.zmax) * (Fog_inf.ffar + Fog_inf.fnear) / (Fog_inf.ffar - Fog_inf.fnear)
                    + (Fog_inf.zmin + Fog_inf.zmax)) * 0.5f;
    Fog_inf.scale = Fog_inf.ffar * Fog_inf.fnear * (Fog_inf.zmax - Fog_inf.zmin) / (Fog_inf.ffar - Fog_inf.fnear);
}
