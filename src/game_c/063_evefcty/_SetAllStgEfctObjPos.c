#include "063_evefcty.h"

extern EffectVector _arvObjPos[1024];
extern unsigned int _unDispFlag[64];
extern void GetViewZd(EffectVector *);

int _SetAllStgEfctObjPos(SplashSheet *sheet, EffectVector directions[32])
{
    EffectVector view;
    int count, visible, i, life, result = 1;
    float width, height, depth, xmin, ymin, zmin, xmax, ymax, zmax;
    EffectVector *position;
    unsigned int *visibility;

    switch (sheet->mode) {
    case 0:
        width = 1414.2;
        height = 600.0f;
        depth = width;
        count = 512;
        break;
    case 1:
    case 2:
        width = 1414.199951171875f;
        height = 600.0f;
        depth = width;
        count = 512;
        break;
    case 3:
        width = 1000.0f;
        height = 600.0f;
        depth = width;
        count = 512;
        break;
    default:
        return 1;
    }

    GetViewZd(&view);
    xmin = sheet->position.v[0] - (1.0f - view.v[0]) * width * 0.5f;
    ymin = sheet->position.v[1] - (1.0f - view.v[1]) * height * 0.5f;
    zmin = sheet->position.v[2] - (1.0f - view.v[2]) * width * 0.5f;
    xmax = xmin + width;
    ymax = ymin + height;
    zmax = zmin + width;

    visible = count * sheet->fade_count / 300;
    life = sheet->life;
    position = _arvObjPos;
    visibility = _unDispFlag;
    for (i = 0; i < count; i++, position++) {
        ee_vadd_xyzw(position, position, &directions[i & 31]);
        if (((i + life) & 7) == 7) {
            if (position->v[1] > ymax) {
                position->v[1] -= height;
                if (i < visible)
                    visibility[i >> 4] |= 1U << (i & 31);
                else
                    visibility[i >> 4] &= ~(1U << (i & 31));
            } else if (position->v[1] < ymin) {
                position->v[1] += height;
                if (visible < (count >> 1))
                    visibility[i >> 4] &= ~(1U << (i & 31));
            }
            if (position->v[0] > xmax)
                position->v[0] -= width;
            else if (position->v[0] < xmin)
                position->v[0] += width;
            if (position->v[2] > zmax)
                position->v[2] -= depth;
            else if (position->v[2] < zmin)
                position->v[2] += depth;
        }
    }

    if (visible == 0) {
        for (i = 0; i < (count >> 4); i++)
            if (_unDispFlag[i])
                result = 0;
    }
    return result;
}
