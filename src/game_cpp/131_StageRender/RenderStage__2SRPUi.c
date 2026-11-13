/* StageRender.cpp: SR::RenderStage(unsigned int *) - DMA chain for the stage ground models
   (no-light engine for the sea/sky parts, fixed engine for the land), written as C with the
   mangled names. */
typedef unsigned int u_int;
typedef unsigned char u_char;

/* g++ 2.9 vtable entry: this-adjustment, index, function */
typedef struct SRVEntry { short delta, index; u_int *(*pfn)(void *, u_int *, int); } SRVEntry;
typedef struct SRObject { unsigned char pad[68]; int visible, chunked; SRVEntry *vptr; } SRObject;
typedef struct SRCamera { unsigned char pad[444]; float a; unsigned char pad2[12]; float b; } SRCamera;

extern int g_nStageID, g_bVisible;
extern u_char g_fogColor[3];
extern SRObject *_10CBaseScene$m_stageArray[];
extern SRCamera *_13CSceneManager$m_pCamera;
extern int _13CSceneManager$m_pTexManager;
extern const u_int FixEngine[], NoLightEngine[];
extern u_int *SetupFogColor__2PUPUiUcUcUc(u_int *, u_char, u_char, u_char);
extern u_int *DisableAlphaBlend__2PUPUi(u_int *);
extern u_int *EnableAlphaBlend__2PUPUi(u_int *);
extern u_int *AddChunkNormalPacket__2CSPUiP12CFixModelObj(u_int *, SRObject *);

static __inline__ u_int sr_bits(float f) { return *(u_int *)&f; }

#define SR_CALL(obj, slot, p) \
    ((obj)->vptr[slot].pfn((char *)(obj) + (obj)->vptr[slot].delta, p, _13CSceneManager$m_pTexManager))
#define SR_OBJECT(p, obj, w2) \
    p[0] = 0x40000004; \
    p[1] = (u_int)(obj); \
    p += 2; \
    *p++ = (w2); \
    *p++ = 0x6c04000f; \
    p[0] = 0x10000000; \
    p[1] = 0; \
    p += 2; \
    *p++ = 0x14000000; \
    *p++ = 0;

u_int *RenderStage__2SRPUi(u_int *p)
{
    SRObject **arr;
    SRObject *obj;
    float a, b;
    int i;

    if (g_nStageID == -1 || !g_bVisible)
        return p;
    if ((arr = _10CBaseScene$m_stageArray)[2]->visible) {
        p[0] = 0x50000000;
        p[1] = (u_int)NoLightEngine;
        p += 2;
        *p++ = 0x10000000;
        *p++ = 0;
        p = DisableAlphaBlend__2PUPUi(p);
        for (i = 2; i < 6; i++) {
            SRObject *o = arr[i];
            SR_OBJECT(p, o, 0x11000000)
            p = SR_CALL(o, 2, p);
        }
    }
    p = SetupFogColor__2PUPUiUcUcUc(p, g_fogColor[0], g_fogColor[1], g_fogColor[2]);
    p[0] = 0x50000001;
    p[1] = (u_int)FixEngine;
    p += 2;
    a = _13CSceneManager$m_pCamera->a;
    b = _13CSceneManager$m_pCamera->b;
    *p++ = 0x10000000;
    *p++ = 0x6c010013;
    *p++ = 0;
    *p++ = 0;
    *p++ = *(u_int *)&a;
    *p++ = *(u_int *)&b;
    obj = arr[0];
    SR_OBJECT(p, obj, 0)
    p = DisableAlphaBlend__2PUPUi(p);
    p = SR_CALL(obj, 2, p);
    p = EnableAlphaBlend__2PUPUi(p);
    p = SR_CALL(obj, 3, p);
    obj = arr[1];
    if (obj->visible) {
        if (obj->chunked) {
            p = AddChunkNormalPacket__2CSPUiP12CFixModelObj(p, obj);
        } else {
            SR_OBJECT(p, obj, 0)
            p = DisableAlphaBlend__2PUPUi(p);
            p = SR_CALL(obj, 2, p);
            p = EnableAlphaBlend__2PUPUi(p);
            p = SR_CALL(obj, 3, p);
        }
    }
    return p;
}
