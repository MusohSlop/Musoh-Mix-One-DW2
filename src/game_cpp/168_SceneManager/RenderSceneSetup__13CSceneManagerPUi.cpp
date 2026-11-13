#include "168_SceneManager.h"

u32 *CSceneManager::RenderSceneSetup(u32 *packet)
{
    CLightManager *light;
    sceDmaChan *vif;

    packet[0] = 0x1000000f;
    packet[1] = 0;
    packet += 2;
    *packet++ = 0;
    *packet++ = 0x6c0f0000;
    packet = m_pCamera->AddChunk(packet);
    light = m_pLightManager;
    if (!light->m_mode) {
        *(SLightBlock3 *)packet = light->m_parallel;
    } else {
        *(SLightBlock3 *)packet = light->m_point;
    }
    *(SLightBlock4 *)(packet + 12) = light->m_color;
    packet += 28;
    vif = sceDmaGetChan(1);
    vif->chcr |= 0x40;
    m_pTexManager->m_bFlush = 1;
    m_pTexManager->m_nLastTexture = -1;
    m_pTexManager->m_nBuffer ^= 1;
    return packet;
}
