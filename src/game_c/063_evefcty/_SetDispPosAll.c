#include "ee_macros.h"
#include "247_libvu0.h"

typedef sceVu0FVECTOR DispVector;
typedef sceVu0FMATRIX DispMatrix;

typedef union DispFixed {
    sceVu0IVECTOR v;
    struct {
        unsigned short x, upper_x, y, upper_y, z, upper_z, w, upper_w;
    } low;
} DispFixed;

typedef struct DispVertex {
    unsigned char prefix[8];
    unsigned short u, v;
    unsigned char gapc[12];
    unsigned short x, y;
    int z;
} DispVertex;

typedef struct DispPacket {
    unsigned char commands[64];
    unsigned long long gif_tag[2];
    DispVertex vertices[1024];
} DispPacket;

extern DispVector _arvObjPos[];
extern int _unDispFlag[64];
extern DispMatrix GsWSMATRIX;

int _SetDispPosAll(DispPacket *packet, float width)
{
    DispMatrix world, scaled;
    DispVector projected, vertex, divided;
    DispVector minimum = {1660, 1902, 0, 96};
    DispVector maximum = {2428, 2190, 0, 2048};
    DispVector corners[4], offsets[4] = {
        {40, 40, 40, 0}, {-40, -40, 40, 0}, {-40, 40, -40, 0}, {40, -40, -40, 0}
    };
    DispFixed fixed;
    int written = 0, i, j;
    DispVector *position;
    DispVertex *out;

    sceVu0CopyMatrix(world, GsWSMATRIX);
    sceVu0CopyMatrix(scaled, world);
    scaled[0][2] *= 0.0625f;
    scaled[1][2] *= 0.0625f;
    scaled[2][2] *= 0.0625f;
    scaled[3][2] *= 0.0625f;

    {
        DispVector *src = offsets, *dst = corners;
        for (i = 3; i >= 0; i--, dst++) {
            sceVu0ApplyMatrix(*dst, scaled, *src);
            src++;
        }
    }

    position = _arvObjPos;
    out = packet->vertices;
    for (i = 0; i < 512 && written < 1024; i++, position++) {
        if ((_unDispFlag[i >> 4] >> (i & 31)) & 1) {
            if (sceVu0ClipAll(minimum, maximum, world, position, 1))
                continue;
            sceVu0ApplyMatrix(projected, scaled, *position);
            for (j = 0; j < 4;) {
                float divisor;
                ee_vadd_xyzw(&vertex, &projected, &corners[j]);
                divisor = vertex[3];
                vertex[3] = width;
                sceVu0DivVector(divided, vertex, divisor);
                j++;
                sceVu0FTOI4Vector(fixed.v, divided);
                written++;

                {
                    unsigned short u = fixed.low.x;
                    unsigned short v = fixed.low.y;
                    int w = fixed.v[3];
                    unsigned short w_low = fixed.low.w;
                    int z = fixed.v[2];

                    out->y = v + (w >> 1);
                    out->z = z;
                    out->x = u + w_low;
                    out->u = u;
                    out->v = v;
                    out++;
                }
            }
        }
    }
    return written;
}
