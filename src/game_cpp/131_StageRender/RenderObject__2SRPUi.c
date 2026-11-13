/* StageRender.cpp: SR::RenderObject(unsigned int *) - DMA chain for the stage objects drawn
   with the fixed VU1 engine (written as C with the mangled names). */
typedef unsigned int u_int;
typedef unsigned char u_char;

/* g++ 2.9 vtable entry: this-adjustment, index, function */
typedef struct SRVEntry { short delta, index; u_int *(*pfn)(void *, u_int *, int); } SRVEntry;
typedef struct SRObject { unsigned char pad[76]; SRVEntry *vptr; } SRObject;
typedef struct SRCamera { unsigned char pad[444]; float a; unsigned char pad2[12]; float b; } SRCamera;

extern int g_nStageID, g_bVisible;
extern u_char g_fogColor[3];
extern SRObject *_10CBaseScene$m_stageArray[];
extern SRCamera *_13CSceneManager$m_pCamera;
extern int _13CSceneManager$m_pTexManager;
extern const u_int FixEngine[];
extern u_int *SetupFogColor__2PUPUiUcUcUc(u_int *, u_char, u_char, u_char);
extern u_int *DisableAlphaBlend__2PUPUi(u_int *);
extern u_int *EnableAlphaBlend__2PUPUi(u_int *);

static __inline__ u_int sr_bits(float f) { return *(u_int *)&f; }

#define SR_CALL(obj, slot, p) \
    ((obj)->vptr[slot].pfn((char *)(obj) + (obj)->vptr[slot].delta, p, _13CSceneManager$m_pTexManager))

u_int *RenderObject__2SRPUi(u_int *p)
{
    SRObject *obj;
    int n, i;

    if (g_nStageID == -1 || !g_bVisible)
        return p;
    switch (g_nStageID) {
    case 55: n = 39; break;
    case 56: n = 12; break;
    case 58: n = 25; break;
    case 60: n = 17; break;
    case 59: n = 19; break;
    case 61: n = 16; break;
    default: return p;
    }
    p = SetupFogColor__2PUPUiUcUcUc(p, g_fogColor[0], g_fogColor[1], g_fogColor[2]);
    p[0] = 0x50000001;
    p[1] = (u_int)FixEngine;
    p += 2;
    *p++ = 0x6c010013;
    *p++ = 0;
    *p++ = 0;
    *p++ = sr_bits(_13CSceneManager$m_pCamera->a);
    *p++ = sr_bits(_13CSceneManager$m_pCamera->b);
    *p++ = 0;
    for (i = 6; i < n; i++) {
        obj = _10CBaseScene$m_stageArray[i];
        p[0] = 0x40000004;
        p[1] = (u_int)obj;
        p += 2;
        *p++ = 0x10000000;
        *p++ = 0x6c04000f;
        p[0] = 0x10000000;
        p[1] = 0;
        p += 2;
        *p++ = 0x14000000;
        *p++ = 0;
        p = DisableAlphaBlend__2PUPUi(p);
        p = SR_CALL(obj, 2, p);
        p = EnableAlphaBlend__2PUPUi(p);
        p = SR_CALL(obj, 3, p);
    }
    return p;
}
