typedef unsigned int u32;
extern u32 _2PU$g_enableAlphaEnv[20];
extern u32 _2PU$g_disableZBuffer[20];
extern u32 _2PU$g_defaultDTHE[16];
extern u32 _2PU$g_disableAlphaEnv[8];
extern u32 _2PU$g_setupShadow[16];
u32 *EnableAlphaBlend__2PUPUi(u32 *p) {p[1]=(u32)_2PU$g_enableAlphaEnv;p[0]=0x40000005;p[2]=0;p[3]=0;return p+4;}
u32 *DisableZBuffer__2PUPUi(u32 *p) {p[1]=(u32)_2PU$g_disableZBuffer;p[0]=0x40000005;p[2]=0;p[3]=0;return p+4;}
u32 *SetupDefaultDTHE__2PUPUi(u32 *p) {p[1]=(u32)_2PU$g_defaultDTHE;p[0]=0x40000004;p[2]=0;p[3]=0;return p+4;}
