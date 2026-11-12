#include "ee_macros.h"
#include "009_gsfunc.h"

static __inline__ void calc_coordinate(GsCoord *coordinate)
{
    if (coordinate->dirty)
        coordinate->dirty = 0;
    else
        ee_vu0_rotzyx_trans(coordinate->matrix, coordinate->angles, coordinate->translation);
}

void set_coordinate(GsDraw *draw)
{
    unsigned int i;
    GsCoord *coordinate;

    if (!(gGameMode & 4) && *draw->motion->flags < 0) {
        GsMotion *motion = draw->motion;
        float angle = motion->direction[1] - motion->coordinate.angles[1];
        coordinate = draw->coordinates + 10;
        if (angle > 3.1415927410125732f)
            angle -= 6.2831854820251465f;
        else if (angle <= -3.1415927410125732f)
            angle += 6.2831854820251465f;
        coordinate->angles[0] = -1.5707963705062866f - angle;
        coordinate->angles[2] = motion->direction[0];
        coordinate->dirty = 0;
    }
    coordinate = draw->coordinates;
    for (i = 0; i < (unsigned int)draw->count; i++, coordinate++)
        calc_coordinate(coordinate);
}
