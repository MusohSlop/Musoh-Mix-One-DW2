#include "166_CoreShader.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif

u32 *CS::AddChunkFixObj(u32 *packet, CFixModelObj *object,
                       CModelData::SPrimData *prim, const int count)
{
    CTextureManager *textures = CSceneManager::m_pTexManager;
    CCamera *camera = CSceneManager::m_pCamera;
    int lastTexture = -1;
    CMatrix inverse;
    float (*viewClip)[4] = g_microMatrix.slots[g_microMatrix.index].viewClip;
    sceVu0MulMatrix(viewClip, camera->projection.data, camera->view.data);
    GetClipScreenMatrix(g_microMatrix.slots[g_microMatrix.index].clipScreen,
                        (float)g_pDisplayInfo->width, (float)g_pDisplayInfo->height,
                        (float)g_pDisplayInfo->x, (float)g_pDisplayInfo->y,
                        g_pDisplayInfo->depth);
    for (int i = 0; i < 3; i++) {
        g_vecLightColor[i].x = CSceneManager::m_pLightManager->color[i].x;
        g_vecLightColor[i].y = CSceneManager::m_pLightManager->color[i].y;
        g_vecLightColor[i].z = CSceneManager::m_pLightManager->color[i].z;
    }
    CVector *colors = CSceneManager::m_pLightManager->GetColors();
    g_vecAmbient.x = colors[3].x;
    g_vecAmbient.y = colors[3].y;
    g_vecAmbient.z = colors[3].z;
    sceVu0InversMatrix(inverse.data, object->world.data);
    inverse.data[3][0] = inverse.data[3][1] = inverse.data[3][2] = 0.0f;
    for (int i = 0; i < 3; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        g_vecLightDir[i].x = -*(float *)((i << 2) + (__UINTPTR_TYPE__)CSceneManager::m_pLightManager);
#else
        g_vecLightDir[i].x = -*(float *)((i << 2) + (u32)CSceneManager::m_pLightManager);
#endif
        g_vecLightDir[i].y = -CSceneManager::m_pLightManager->parallel[1][i];
        g_vecLightDir[i].z = -CSceneManager::m_pLightManager->parallel[2][i];
        g_vecLightDir[i] *= inverse;
    }
    sceVu0MulMatrix(g_matL2C, viewClip, object->world.data);
    g_matL2W = object->world;
    g_matW2L = inverse;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on()) {
        /* PC: the object's matrix (qw 15-18), the clip and screen matrices (qw 0-7) and the MSCAL 0 as scene jobs; after
           the batches the camera's matrices back at qw 0-7 */
        u32 *data;
        packet = dw2_scene_block(packet, 15, object, 4, 0);
        data = g_microMatrix.AddChunk(packet) - 32;
        packet = dw2_scene_block(packet, 0, data, 8, 1);
        packet = dw2_scene_start(packet, 0);
        for (int i = 0; i < count; i++, prim++) {
            if (prim->texture != lastTexture) {
                lastTexture = prim->texture;
                packet = textures->AddChunk(packet, lastTexture, 0);
            }
            packet = RenderTriangleScissor(packet, prim);
        }
        data = camera->AddChunk(packet) - 32;
        return dw2_scene_block(packet, 0, data, 8, 1);
    }
    return packet;   /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
    packet[1] = (u32)object;
    packet[0] = 0x40000004;
    packet += 2;
    *packet++ = 0x11000000;
    *packet++ = 0x6c04000f;
    packet[0] = 0x10000008;
    packet[3] = 0x6c080000;
    packet[1] = 0;
    packet[2] = 0;
    packet = g_microMatrix.AddChunk(packet + 4);
    packet[0] = 0x10000000;
    packet[1] = 0;
    packet += 2;
    *packet++ = 0x14000000;
    *packet++ = 0;
    for (int i = 0; i < count; i++, prim++) {
        if (prim->texture != lastTexture) {
            lastTexture = prim->texture;
            packet = textures->AddChunk(packet, lastTexture, 0);
        }
        packet = RenderTriangleScissor(packet, prim);
    }
    packet[1] = 0;
    packet[0] = 0x10000008;
    packet += 2;
    *packet++ = 0;
    *packet++ = 0x6c080000;
    return camera->AddChunk(packet);
#endif
}
