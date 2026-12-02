#include "frame_parity.h"
#include "ee_macros.h"
#include "059_evefunc.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

#define SCRATCH_BUFFER (DW2_FRAME_PARITY)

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
    {
        MeteorMger *p = &_sMeteorMger;

        if (angle > 3.1415927410125732f)
            angle -= 6.2831854820251465f;
        else if (angle <= -3.1415927410125732f)
            angle += 6.2831854820251465f;
        p->angle = angle;
    }
}

void _EventMeteorAnim(void)
{
    sceVu0FVECTOR v;
    MeteorMger *meteor;
    u64 rgba;
    float angle, sx, sy, c, s;
    int frame, gray;

    if (!_sMotEveData.meteor_active)
        return;
    frame = _sMeteorMger.count;
    if (frame >= 46)
        return;
    if (frame < 15) {
        gray = ((frame + 1) * 16) & 0xff;
        _sMeteorMger.size += 1.0f;
    } else if (frame < 30) {
        gray = 255;
    } else {
        gray = ((45 - frame) * 16) & 0xff;
        if (gray < 0) {
            gray = 0;
        }
        _sMeteorMger.size -= 1.0f;
        if (_sMeteorMger.size < 0.0f) {
            _sMeteorMger.size = 0.0f;
        }
    }
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        rgba = meteor_rgbaq(gray);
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

    /* XYZ2 uses a 12.4 coordinate in each 16-bit screen lane. */
    angle = _sMeteorMger.angle;
    {
        float size;
        s = ee_vu0_sin(angle) * (size = _sMeteorMger.size);
        c = ee_vu0_cos(angle) * size;
    }
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        tile->vertex[0].x = (unsigned int)fptosi(v[0] + s) << 4;
    }
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        tile->vertex[0].y = (unsigned int)fptosi(v[1] + c * 0.5f) << 4;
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
        tile->vertex[1].x = (unsigned int)fptosi(x + s) << 4;
        sx = x;
        {
            float y = v[1];
            tile->vertex[1].y = (unsigned int)fptosi(y + c * 0.5f) << 4;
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
        tile->vertex[2].x = (unsigned int)fptosi(sx + s) << 4;
        tile->vertex[2].y = (unsigned int)fptosi(sy + c * 0.5f) << 4;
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
        float sine = ee_vu0_sin(angle);
        float size;

        meteor = &_sMeteorMger;
        size = meteor->size;
        s = sine * size;
        c = ee_vu0_cos(angle) * size;
    }
    {
        GourTex *tile = &_sMeteorData[SCRATCH_BUFFER].tile;
        tile->vertex[3].x = (unsigned int)fptosi(sx + s) << 4;
        tile->vertex[3].y = (unsigned int)fptosi(sy + c * 0.5f) << 4;
        tile->vertex[3].z = 0xffff;
    }

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the streak as the renderer's draws, in the order of its packet (docs/pc_port/native/layouts/fade_screen.md) */
        MeteorData *m = &_sMeteorData[SCRATCH_BUFFER];
        int i;
        d2_open(m, 13);
        d2_tag(0, 0);                   /* TEXA, TEST_2, ALPHA_2 */
        d2_ads(m->ad, 3);
        d2_tag_end();
        d2_tag(0, 0);                   /* TEX0_2, PRIM, then RGBAQ, UV, XYZ2 a corner */
        d2_word(7, m->tile.head[2]);
        d2_word(0, m->tile.head[3]);
        for (i = 0; i < 4; i++) {
            GourTexVertex *v = &m->tile.vertex[i];
            d2_word(1, v->rgba);
            d2_word(3, (u64)v->u | (u64)v->v << 16);
            d2_word(5, D2_XYZ(v->x, v->y, v->z));
        }
        d2_tag_end();
        d2_close(&gVif1Packet[SCRATCH_BUFFER]);
    }
#else
    sceVif1PkRef(&gVif1Packet[SCRATCH_BUFFER], &_sMeteorData[SCRATCH_BUFFER], 13, 0, 0, 0);
#endif
    advance_meteor(meteor);
}
