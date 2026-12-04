typedef unsigned char u8;
#include "region.h"
typedef struct { int width,height; } DisplayInfo;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a GCC 2.9 vtable (tools/pc_port/cxx_virtual.py): entries {short delta, index; function}, 16 bytes on
   x86-64; Init is entry 3 */
typedef struct { u8 pad[3 * (__SIZEOF_POINTER__ == 8 ? 16 : 8)]; short adjust; short unused; int (*initialize)(void *,short,short); } SceneVtable;
#else
typedef struct { u8 pad[24]; short adjust; short unused; int (*initialize)(void *,short,short); } SceneVtable;
#endif
typedef struct { SceneVtable *vtable; } Scene;
extern DisplayInfo *g_pDisplayInfo;
extern int _16_GLOBAL_$N$g_pad$g_nWaitCount;
extern Scene *_16_GLOBAL_$N$g_pad$g_sceneTable[11];
extern int g_nSceneID;
extern Scene *_16_GLOBAL_$N$g_pad$g_pScene;
extern short _16_GLOBAL_$N$g_pad$g_nPixelFormat;
extern int _16_GLOBAL_$N$g_pad$g_nScreenHeight;
extern void ResetCamera__16_GLOBAL_$N$g_padv(void);
extern void ApplyLight__16_GLOBAL_$N$g_padv(void);
int InitScene__16_GLOBAL_$N$g_padv(void) {
#if DW2_REGION >= DW2_REGION_EU
    short base;
#else
    short base=(g_pDisplayInfo->width*g_pDisplayInfo->height)/16;
#endif
    g_nSceneID=0;
    _16_GLOBAL_$N$g_pad$g_pScene=_16_GLOBAL_$N$g_pad$g_sceneTable[0];
#if DW2_REGION >= DW2_REGION_EU
    /* SLES_500.57: the screen height times 40 (640*height/16), set after the scene pointer, with no 30 Hz override. */
    base=_16_GLOBAL_$N$g_pad$g_nScreenHeight*40;
#endif
#if DW2_REGION < DW2_REGION_EU
    if(_16_GLOBAL_$N$g_pad$g_nWaitCount==2 && !_16_GLOBAL_$N$g_pad$g_nPixelFormat) base=0x3500;
#endif
    if(!_16_GLOBAL_$N$g_pad$g_pScene->vtable->initialize((u8 *)_16_GLOBAL_$N$g_pad$g_pScene+_16_GLOBAL_$N$g_pad$g_pScene->vtable->adjust,base,0x3ffc)) return 0;
    ResetCamera__16_GLOBAL_$N$g_padv();
    ApplyLight__16_GLOBAL_$N$g_padv();
    return 1;
}
