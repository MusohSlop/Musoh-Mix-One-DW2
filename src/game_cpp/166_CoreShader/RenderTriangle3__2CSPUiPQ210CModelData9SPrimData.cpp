#include "166_CoreShader.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"     /* PC: the strips recorded into the opening's list */
#endif

/* CVector with its inline constructors and conversion, as this function uses them. */
struct SVec : CVector {
    SVec() { Unit(); }
    SVec(float vx, float vy, float vz, float vw) { x = vx; y = vy; z = vz; w = vw; }
    SVec(const Components &v) { sceVu0CopyVector(&x, (float *)v); }
    operator Components&() { return *(Components *)&x; }
};

struct SMatrix : CMatrix {
    float *operator[](int i) { return data[i]; }
};

u32 *CS::RenderTriangle3(u32 *packet, CModelData::SPrimData *prim)
{
    u32 *data = prim->data;
    int count = data[1] & 0x7fff;
    u32 *cursor = data + 6;
    float (*textureCoords)[2] = (float (*)[2])cursor;
    cursor = (u32 *)((char *)cursor + count * 8 + 4);
    u8 (*colors)[4] = (u8 (*)[4])cursor;
    cursor = (u32 *)((char *)cursor + count * 4 + 4);
    float (*positions)[3] = (float (*)[3])cursor;
    cursor = (u32 *)((char *)cursor + count * 12);
    float (*normals)[3] = (float (*)[3])cursor;
    u32 clip = 0;
    SVec eye(CSceneManager::m_pCamera->position);
    eye *= g_matW2L;
    int qwc = count;
    qwc *= 3;
    qwc += 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the strip recorded into the opening's list (port/include/dw2_draw2d.h): a Gouraud, textured triangle strip,
       per vertex ST (with Q), RGBAQ, XYZF2 */
    d2_list_begin();
    d2_direct();
    d2_tag(1, 0x1c);
#else
    packet[1] = 0;
    packet[0] = qwc | 0x10000000;
    packet += 2;
    *packet++ = 0;
    *packet++ = qwc | 0x50000000;
    // The GIF tag sets the triangle-strip PRIM and selects ST, RGBAQ and XYZF2.
    ((u64 *)packet)[0] = (u64)(count | 0x8000) | ((u64)1 << 46)
        | ((u64)0x1c << 47) | ((u64)3 << 60);
    ((u64 *)packet)[1] = 0x412;
    packet += 4;
#endif
    for (int i = 0; i < count; i++, colors++, positions++, normals++) {
        int j;
        SVec position((*positions)[0], (*positions)[1], (*positions)[2], 1.0f);
        clip <<= 6;
        position *= *(CMatrix *)g_matL2C;
        clip |= (position.x > position.w ? 1 : 0) | (position.x < -position.w ? 2 : 0)
            | (position.y > position.w ? 4 : 0) | (position.y < -position.w ? 8 : 0)
            | (position.z > position.w ? 16 : 0) | (position.z < -position.w ? 32 : 0);
        float q = 1.0f / position.w;
        position *= q;
        {
            SVec normal((*normals)[0], (*normals)[1], (*normals)[2], 0.0f);
            normal *= g_matL2W;
            float angle = acosf(normal[1]);
            float texture[4];
            texture[0] = asinf(normal[0] / sinf(angle)) / g_fPI;
            texture[1] = 1.0f - (angle / g_fPI - 0.25f);
            texture[2] = 1.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            {
                float st[4] __attribute__((aligned(16)));
                sceVu0ScaleVector(st, texture, q);
                d2_st(st[0], st[1], st[2], 1);
            }
        }
#else
            sceVu0ScaleVector((float *)packet, texture, q);
        }
        packet += 4;
#endif
        SVec color(0, 0, 0, 0);
        SVec normal((*normals)[0], (*normals)[1], (*normals)[2], 0.0f);
        float scaled[4];
        for (j = 0; j < 3; j++) {
            float strength = -sceVu0InnerProduct(&g_vecLightDir[j].x, normal);
            if (strength < 0.0f) strength = 0.0f;
            sceVu0ScaleVectorXYZ(scaled, &g_vecLightColor[j].x, strength);
            color += SVec(scaled);
        }
        color += g_vecAmbient;
        float rgba[4];
        u8 *input = *colors;
        for (int c = 0; c < 4; c++) {
            if (1.0f < color[c])
                rgba[c] = input[c];
            else
                rgba[c] = input[c] * color[c];
        }
        color.x = color.y = color.z = 0.0f;
        for (j = 0; j < 3; j++) {
            SVec reflected(g_vecLightDir[j]);
            reflected[0] = -reflected[0];
            reflected[1] = -reflected[1];
            reflected[2] = -reflected[2];
            SMatrix basis;
            SVec up(0, 1, 0, 1);
            SVec right, side;
            SVec normal((*normals)[0], (*normals)[1], (*normals)[2], 0.0f);
            if (normal.x < g_fEpsilon && -g_fEpsilon < normal.x &&
                normal.z < g_fEpsilon && -g_fEpsilon < normal.z) {
                up.x = -normal[1];
                up.y = 0;
            }
            OuterProduct(right, up, normal);
            OuterProduct(side, normal, right);
            for (int axis = 0; axis < 3; axis++) {
                basis[axis][0] = right[axis];
                basis[axis][1] = side[axis];
                basis[axis][2] = normal[axis];
            }
            reflected *= basis;
            reflected[0] = -reflected[0];
            reflected[1] = -reflected[1];
            SMatrix inverseBasis;
            for (int axis = 0; axis < 3; axis++) {
                inverseBasis[0][axis] = right[axis];
                inverseBasis[1][axis] = side[axis];
                inverseBasis[2][axis] = normal[axis];
            }
            reflected *= inverseBasis;
            SVec direction;
            SVec point((*positions)[0], (*positions)[1], (*positions)[2], 1.0f);
            sceVu0SubVector(direction, eye, point);
            direction.Normalize();
            float strength = sceVu0InnerProduct(reflected, direction);
            if (strength > 0.0f) {
                float power = powf(strength, 5.0f);
                sceVu0ScaleVectorXYZ(scaled, &g_vecLightColor[j].x, power);
                color += SVec(scaled);
            }
        }
        for (int c = 0; c < 3; c++) {
            float specularColor[3] = {255.0f, 255.0f, 255.0f};
            rgba[c] += specularColor[c] * color[c];
            if (rgba[c] > 255.0f) rgba[c] = 255.0f;
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        {
            int c[4] __attribute__((aligned(16))), x[4] __attribute__((aligned(16)));
            sceVu0FTOI0Vector(c, rgba);
            d2_p_rgba(c[0], c[1], c[2], c[3]);
            position *= CSceneManager::m_pCamera->screen;
            sceVu0FTOI4Vector(x, &position.x);
            d2_p_xyzf(x[0], x[1], x[2], clip & 0x3ffff ? 0x8000 : 0);
        }
    }
    d2_tag_end();
    d2_list_end(packet);
#else
        sceVu0FTOI0Vector((int *)packet, rgba);
        packet += 4;
        position *= CSceneManager::m_pCamera->screen;
        sceVu0FTOI4Vector((int *)packet, &position.x);
        packet += 3;
        *packet++ = clip & 0x3ffff ? 0x8000 : 0;
    }
#endif
    return packet;
}
