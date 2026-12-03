typedef unsigned int u32;
typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif
extern u32 *DisableAlphaBlend__2PUPUi(u32 *);
extern u32 *AddChunkNormalPacket__10CPlaneObj2PUiP15CTextureManager(void *,u32 *,void *);
extern u8 g_planeObj[];
extern u8 ParallelEngine[];
extern void *_13CSceneManager$m_pTexManager;
u32 *RenderFloor__2SRPUi(u32 *packet) {
    packet=DisableAlphaBlend__2PUPUi(packet);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if(dw2_scene_on())   /* PC: the engine and its MSCAL 0 as a scene job */
        return AddChunkNormalPacket__10CPlaneObj2PUiP15CTextureManager(g_planeObj,dw2_scene_engine(packet,DW2_PARALLEL_ENGINE,1),_13CSceneManager$m_pTexManager);
    return packet;   /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
    packet[0]=0x50000000;
    packet[1]=(u32)ParallelEngine;
    packet[2]=0;
    packet[3]=0;
    packet[4]=0x10000000;
    packet[5]=0;
    packet[6]=0x14000000;
    packet[7]=0;
    return AddChunkNormalPacket__10CPlaneObj2PUiP15CTextureManager(g_planeObj,packet+8,_13CSceneManager$m_pTexManager);
#endif
}
