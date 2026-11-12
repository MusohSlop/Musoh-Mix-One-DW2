#include "ee_macros.h"
#include "009_gsfunc.h"

void GsInitCoordinate2(GsCoord *parent, GsCoord *coord)
{
    ee_unit_matrix(coord->matrix);
    coord->parent = parent;
}
