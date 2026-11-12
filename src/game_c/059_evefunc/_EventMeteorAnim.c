#include "ee_macros.h"
#include "059_evefunc.h"

#define SCRATCH_BUFFER (*(int *)0x70003ffc)

static __inline__ u64 meteor_rgbaq(u64 r, u64 g, u64 b)
{
    return (r | 0x100000000ULL) | ((b << 16) | (g << 8)) | 0x80000000ULL;
}

void _EventMeteorAnim(void)
{
    sceVu0FVECTOR v;
    GourTex *tile;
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
    rgba = meteor_rgbaq(alpha, alpha, alpha);
    tile = &_sMeteorData[SCRATCH_BUFFER].tile;
    tile->vertex[3].rgba = rgba;
    tile->vertex[0].rgba = rgba;
    tile->vertex[1].rgba = rgba;
    tile->vertex[2].rgba = rgba;
    ee_vscale_xyz(v, _sMeteorMger.dir, _sMeteorMger.speed);
    v[3] = 0.0f;
    ee_vadd_xyzw(_sMeteorMger.start, _sMeteorMger.start, v);
    sceVu0ApplyMatrix(v, GsWSMATRIX, _sMeteorMger.start);
    sceVu0DivVectorXYZ(v, v, v[3]);

    angle = _sMeteorMger.angle;
    s = ee_vu0_sin(angle) * _sMeteorMger.size;
    c = ee_vu0_cos(angle) * _sMeteorMger.size;
    _sMeteorData[SCRATCH_BUFFER].tile.vertex[0].x = fptosi(v[0] + s) << 4;
    _sMeteorData[SCRATCH_BUFFER].tile.vertex[0].y = fptosi(v[1] + c * 0.5f) << 4;
    _sMeteorData[SCRATCH_BUFFER].tile.vertex[0].z = 0xffff;

    angle = eve_wrap_angle(angle + -1.5707963705062866f);
    sx = v[0];
    sy = v[1];
    s = ee_vu0_sin(angle) * _sMeteorMger.size;
    c = ee_vu0_cos(angle) * _sMeteorMger.size;
    tile = &_sMeteorData[SCRATCH_BUFFER].tile;
    tile->vertex[1].x = fptosi(sx + s) << 4;
    tile->vertex[1].y = fptosi(sy + c * 0.5f) << 4;
    tile->vertex[1].z = 0xffff;

    angle = eve_wrap_angle(angle + 3.1415927410125732f);
    s = ee_vu0_sin(angle) * _sMeteorMger.size;
    c = ee_vu0_cos(angle) * _sMeteorMger.size;
    tile = &_sMeteorData[SCRATCH_BUFFER].tile;
    tile->vertex[2].x = fptosi(sx + s) << 4;
    tile->vertex[2].y = fptosi(sy + c * 0.5f) << 4;
    tile->vertex[2].z = 0xffff;

    angle = eve_wrap_angle(angle + 1.5707963705062866f);
    s = ee_vu0_sin(angle) * _sMeteorMger.size;
    c = ee_vu0_cos(angle) * _sMeteorMger.size;
    tile = &_sMeteorData[SCRATCH_BUFFER].tile;
    tile->vertex[3].x = fptosi(sx + s) << 4;
    tile->vertex[3].y = fptosi(sy + c * 0.5f) << 4;
    tile->vertex[3].z = 0xffff;

    sceVif1PkRef(&gVif1Packet[SCRATCH_BUFFER], &_sMeteorData[SCRATCH_BUFFER], 13, 0, 0, 0);
    _sMeteorMger.angle += 0.13962633907794952f;
    _sMeteorMger.speed += 4.0f;
    _sMeteorMger.count++;
    _sMeteorMger.angle = eve_normalize_angle(_sMeteorMger.angle);
}
