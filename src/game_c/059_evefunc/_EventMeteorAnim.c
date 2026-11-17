#include "ee_macros.h"
#include "059_evefunc.h"

#define SCRATCH_BUFFER (*(int *)0x70003ffc)

static __inline__ u64 meteor_rgbaq(u64 gray)
{
    u64 green = gray << 8;
    u64 blue = gray << 16;
    u64 rgb = blue | green;
    u64 rgba = gray | 0x100000000ULL;

    rgba |= rgb;
    return rgba | 0x80000000ULL;
}

static __inline__ void advance_meteor(MeteorMger *m)
{
    float angle = m->angle + 0.13962633907794952f;

    m->angle = angle;
    m->speed += 4.0f;
    m->count++;
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle <= -3.1415927410125732f)
        angle += 6.2831854820251465f;
    m->angle = angle;
}

void _EventMeteorAnim(void)
{
    sceVu0FVECTOR v;
    u64 rgba;
    float angle, sx, sy, c, s;
    int alpha;

    if (!_sMotEveData.meteor_active || _sMeteorMger.count >= 46) {
        return;
    }
    if (_sMeteorMger.count < 15) {
        alpha = ((_sMeteorMger.count + 1) * 16) & 0xff;
        _sMeteorMger.size += 1.0f;
    } else if (_sMeteorMger.count < 30) {
        alpha = 255;
    } else {
        alpha = ((45 - _sMeteorMger.count) * 16) & 0xff;
        if (alpha < 0) {
            alpha = 0;
        }
        _sMeteorMger.size -= 1.0f;
        if (_sMeteorMger.size < 0.0f) {
            _sMeteorMger.size = 0.0f;
        }
    }
    rgba = meteor_rgbaq(alpha);
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        tile->vertex[0].rgba = rgba;
        tile->vertex[1].rgba = rgba;
        tile->vertex[2].rgba = rgba;
        tile->vertex[3].rgba = rgba;
    }
    ee_vscale_xyz(v, _sMeteorMger.dir, _sMeteorMger.speed);
    v[3] = 0.0f;
    ee_vadd_xyzw(_sMeteorMger.start, _sMeteorMger.start, v);
    sceVu0ApplyMatrix(v, GsWSMATRIX, _sMeteorMger.start);
    sceVu0DivVectorXYZ(v, v, v[3]);

    angle = _sMeteorMger.angle;
    {
        float size;
        s = ee_vu0_sin(angle) * (size = _sMeteorMger.size);
        c = ee_vu0_cos(angle) * size;
    }
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        tile->vertex[0].x = fptosi(v[0] + s) << 4;
    }
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        tile->vertex[0].y = fptosi(v[1] + c * 0.5f) << 4;
    }
    _sMeteorData[SCRATCH_BUFFER].tile.vertex[0].z = 0xffff;

    angle += -1.5707963705062866f;
    {
        float result;
        if (angle > 3.1415927410125732f)
            result = angle - 6.2831854820251465f;
        else {
            result = angle;
            if (result <= -3.1415927410125732f)
                result += 6.2831854820251465f;
        }
        angle = result;
    }
    {
        float size;
        s = ee_vu0_sin(angle) * (size = _sMeteorMger.size);
        c = ee_vu0_cos(angle) * size;
    }
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        float x = v[0];
        tile->vertex[1].x = fptosi(x + s) << 4;
        sx = x;
        {
            float y = v[1];
            tile->vertex[1].y = fptosi(y + c * 0.5f) << 4;
            sy = y;
        }
        tile->vertex[1].z = 0xffff;
    }

    angle += 3.1415927410125732f;
    {
        float result;
        if (angle > 3.1415927410125732f)
            result = angle - 6.2831854820251465f;
        else {
            result = angle;
            if (result <= -3.1415927410125732f)
                result += 6.2831854820251465f;
        }
        angle = result;
    }
    {
        float size;
        s = ee_vu0_sin(angle) * (size = _sMeteorMger.size);
        c = ee_vu0_cos(angle) * size;
    }
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        tile->vertex[2].x = fptosi(sx + s) << 4;
        tile->vertex[2].y = fptosi(sy + c * 0.5f) << 4;
        tile->vertex[2].z = 0xffff;
    }

    angle += 1.5707963705062866f;
    {
        float result;
        if (angle > 3.1415927410125732f)
            result = angle - 6.2831854820251465f;
        else {
            result = angle;
            if (result <= -3.1415927410125732f)
                result += 6.2831854820251465f;
        }
        angle = result;
    }
    {
        float size;
        s = ee_vu0_sin(angle) * (size = _sMeteorMger.size);
        c = ee_vu0_cos(angle) * size;
    }
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        tile->vertex[3].x = fptosi(sx + s) << 4;
        tile->vertex[3].y = fptosi(sy + c * 0.5f) << 4;
        tile->vertex[3].z = 0xffff;
    }

    sceVif1PkRef(&gVif1Packet[SCRATCH_BUFFER], &_sMeteorData[SCRATCH_BUFFER], 13, 0, 0, 0);
    advance_meteor(&_sMeteorMger);
}
