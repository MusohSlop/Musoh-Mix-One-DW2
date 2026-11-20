#include "166_CoreShader.h"

static inline void set_basis_columns(CMatrix &matrix, const CVector &x,
                                     const CVector &y, const CVector &z)
{
    float (*out)[4] = matrix.data;
    const float *px = &x.x, *py = &y.x, *pz = &z.x;
    for (int axis = 0; axis < 3; axis++) {
        (*out)[0] = *px++;
        (*out)[1] = *py++;
        (*out)[2] = *pz++;
        out++;
    }
}

static inline void set_basis_rows(CMatrix &matrix, const CVector &x,
                                  const CVector &y, const CVector &z)
{
    for (int axis = 0; axis < 3; axis++) {
        matrix.data[0][axis] = (&x.x)[axis];
        matrix.data[1][axis] = (&y.x)[axis];
        matrix.data[2][axis] = (&z.x)[axis];
    }
}

u32 *CS::RenderTriangle3(u32 *packet, CModelData::SPrimData *prim)
{
    CVector eye;
    u32 *data = prim->data;
    int count = data[1] & 0x7fff;
    float (*textureCoords)[2] = (float (*)[2])(data + 6);
    u8 (*colors)[4] = (u8 (*)[4])((u8 *)(textureCoords + count) + sizeof(u32));
    float (*positions)[3] = (float (*)[3])((u8 *)(colors + count) + sizeof(u32));
    float (*normals)[3] = positions + count;
    u32 clip = 0;
    int i, j;
    sceVu0CopyVector(&eye.x, CSceneManager::m_pCamera->position);
    eye *= g_matW2L;
    int qwc = count * 3 + 1;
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
    for (i = 0; i < count; i++, colors++, positions++, normals++) {
        CVector position, color, texture, scaled, rgba;
        position.Set((*positions)[0], (*positions)[1], (*positions)[2], 1.0f);
        clip <<= 6;
        position *= *(CMatrix *)g_matL2C;
        u32 mask = position.x > position.w ? 1 : 0;
        float negativeW = -position.w;
        if (position.x < negativeW) mask |= 2;
        if (position.w < position.y) mask |= 4;
        if (position.y < negativeW) mask |= 8;
        u32 zmask = mask;
        if (position.w < position.z) zmask |= 16;
        u32 nextClip;
        if (position.z < negativeW) { nextClip = clip | 32; nextClip |= zmask; }
        else nextClip = clip | zmask;
        float q = 1.0f / position.w;
        clip = nextClip;
        position *= q;
        color.Set((*normals)[0], (*normals)[1], (*normals)[2], 0.0f);
        CVector &worldNormal = color;
        worldNormal *= g_matL2W;
        float angle = acosf(worldNormal.y);
        texture.x = asinf(color.x / sinf(angle)) / g_fPI;
        texture.y = 1.0f - (angle / g_fPI - 0.25f);
        texture.z = 1.0f;
        sceVu0ScaleVector((float *)packet, &texture.x, q);
        packet += 4;
        color.Set(0, 0, 0, 0);
        texture.Set((*normals)[0], (*normals)[1], (*normals)[2], 0.0f);
        CVector *pt = &rgba;
        float zero = color.x;
        for (j = 0; j < 3; j++) {
            float strength = -sceVu0InnerProduct(&g_vecLightDir[j].x, &texture.x);
            if (strength < zero) strength = 0;
            sceVu0ScaleVectorXYZ(&scaled.x, &g_vecLightColor[j].x, strength);
            sceVu0CopyVector(&rgba.x, &scaled.x);
            color += *pt;
        }
        color += g_vecAmbient;
        u32 *xyzPacket = packet + 4;
        float *component = &color.x;
        float *output = &pt->x;
        u8 *input = *colors;
        for (int c = 0; c < 4; c++) {
            if (1.0f < *component)
                *output = *input;
            else
                *output = *input * *component;
            output++;
            input++;
            component++;
        }
        float epsilon = g_fEpsilon;
        color.x = color.y = color.z = 0.0f;
        for (j = 0; j < 3; j++) {
            CVector reflected;
            sceVu0CopyVector(&reflected.x, g_vecLightDir[j]);
            reflected.x = -reflected.x;
            reflected.y = -reflected.y;
            reflected.z = -reflected.z;
            CMatrix basis;
            CVector up, right, side, normal;
            up.Set(0, 1, 0, 1);
            right.Unit();
            side.Unit();
            normal.Set((*normals)[0], (*normals)[1], (*normals)[2], 0.0f);
            CVector *pn = &normal;
            if (normal.x < epsilon && -epsilon < normal.x &&
                normal.z < epsilon && -epsilon < normal.z) {
                up.y = 0;
                up.x = -pn->y;
            }
            OuterProduct(*(CVector::Components *)&right, *(const CVector::Components *)&up,
                         *(const CVector::Components *)&normal);
            OuterProduct(*(CVector::Components *)&side, *(const CVector::Components *)&normal,
                         *(const CVector::Components *)&right);
            set_basis_columns(basis, right, side, normal);
            reflected *= basis;
            reflected.x = -reflected.x;
            reflected.y = -reflected.y;
            CMatrix inverseBasis;
            set_basis_rows(inverseBasis, right, side, normal);
            reflected *= inverseBasis;
            CVector direction, point, contribution;
            direction.Unit();
            point.Set((*positions)[0], (*positions)[1], (*positions)[2], 1.0f);
            sceVu0SubVector(&direction.x, &eye.x, &point.x);
            direction.Normalize();
            float strength = sceVu0InnerProduct(&reflected.x, &direction.x);
            if (strength > 0.0f) {
                float power = powf(strength, 5.0f);
                sceVu0ScaleVectorXYZ(&scaled.x, &g_vecLightColor[j].x, power);
                sceVu0CopyVector(&contribution.x, &scaled.x);
                color += contribution;
            }
        }
        float *diffuseComponent = &pt->x;
        float *specularComponent = &color.x;
        for (int c = 0; c < 3; c++) {
            float specularColor[3] = {255.0f, 255.0f, 255.0f};
            float value = *diffuseComponent + specularColor[c] * *specularComponent;
            *diffuseComponent = value;
            if (value > 255.0f) *diffuseComponent = 255.0f;
            diffuseComponent++;
            specularComponent++;
        }
        sceVu0FTOI0Vector((int *)packet, &pt->x);
        packet = xyzPacket;
        position *= CSceneManager::m_pCamera->screen;
        sceVu0FTOI4Vector((int *)packet, &position.x);
        packet += 3;
        *packet++ = clip & 0x3ffff ? 0x8000 : 0;
    }
    return packet;
}
