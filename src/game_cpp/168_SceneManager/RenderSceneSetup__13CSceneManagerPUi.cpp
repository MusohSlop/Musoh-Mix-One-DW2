#include "168_SceneManager.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#include "dw2_native.h"
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
extern "C" void *memcpy(void *, const void *, unsigned);
#endif

static inline u32 *AddLightChunk(CLightManager *light, u32 *packet)
{
    if (!light->m_mode) {
        memcpy(packet, &light->m_parallel, sizeof(light->m_parallel));
    } else {
        memcpy(packet, &light->m_point, sizeof(light->m_point));
    }
    packet += 12;
    memcpy(packet, &light->m_color, sizeof(light->m_color));
    packet += 16;
    return packet;
}

static inline void ResetTextures(CTextureManager *textures)
{
    short noTexture = -1;
    textures->m_bFlush = 1;
    textures->m_nLastTexture = noTexture;
    textures->m_nBuffer ^= 1;
}

u32 *CSceneManager::RenderSceneSetup(u32 *packet)
{
    sceDmaChan *vif;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on()) {
        /* PC: the camera and lights as the scenes' set-up, in place of their upload to VU qw 0-14 */
        u32 *start = packet;
        packet = m_pCamera->AddChunk(packet + 4);
        AddLightChunk(m_pLightManager, packet);
        vif = (sceDmaChan *)d2_channel(1);   /* (a control word nothing reads: port/src/draw2d.c) */
        vif->chcr.TTE = 1;
        ResetTextures(m_pTexManager);
        return dw2_scene_setup(start, start + 4);
    }
    ResetTextures(m_pTexManager); return packet;   /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else

    packet[0] = 0x1000000f;
    packet[1] = 0;
    packet += 2;
    *packet++ = 0;
    *packet++ = 0x6c0f0000;
    packet = m_pCamera->AddChunk(packet);
    packet = AddLightChunk(m_pLightManager,packet);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    vif = (sceDmaChan *)d2_channel(1);
#else
    vif = sceDmaGetChan(1);
#endif
    vif->chcr.TTE = 1;
    ResetTextures(m_pTexManager);
    return packet;
#endif
}
