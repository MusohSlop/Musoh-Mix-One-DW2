/* Data of 168_SceneManager.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct __dw2_vte { short delta, index; void *fn; };   /* cxx_virtual.py's vtable entry */
#endif

extern u_char Clear__10CSdfReader[];
extern u_char Clear__13CSceneManager[];
extern u_char CreateFromSDF__13CSceneManagerPUI80[];
extern u_char CreateFromSdfReader__13CSceneManager[];
extern u_char Create__13CSceneManagerss[];
extern u_char ReadFromSDF__13CSceneManagerPCc[];
extern u_char RenderScene__13CSceneManagerPUi[];
extern u_char SetDisplayInfo__13CSceneManageriiiiffs[];
extern u_char Update__13CSceneManager[];
extern u_char __tf10CSdfReader[];
extern u_char __tf13CSceneManager[];
#if DW2_REGION >= DW2_REGION_FR
extern u_char __tf7CCamera[];
#elif DW2_REGION >= DW2_REGION_EU
#else
extern u_char __tf7CCamera[];
#endif
extern u_char sym____10CSdfReader[] __asm__("_$_10CSdfReader");
extern u_char sym____13CSceneManager[] __asm__("_$_13CSceneManager");
extern u_char sym____7CCamera[] __asm__("_$_7CCamera");

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__13CSceneManager_m_motionArray[1030] __asm__("_13CSceneManager$m_motionArray") __attribute__((aligned(16)));
#else
extern u_int sym__13CSceneManager_m_motionArray[515] __asm__("_13CSceneManager$m_motionArray");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__13CSceneManager_m_modelArray[8196] __asm__("_13CSceneManager$m_modelArray") __attribute__((aligned(16)));
#else
extern u_int sym__13CSceneManager_m_modelArray[515] __asm__("_13CSceneManager$m_modelArray");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__13CSceneManager_m_objArray[1036] __asm__("_13CSceneManager$m_objArray") __attribute__((aligned(16)));
#else
extern u_int sym__13CSceneManager_m_objArray[515] __asm__("_13CSceneManager$m_objArray");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_13CSceneManager[10] __asm__("_vt$13CSceneManager");
#else
extern const u_int sym__vt_13CSceneManager[20] __asm__("_vt$13CSceneManager");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_10CSdfReader[3] __asm__("_vt$10CSdfReader");
#else
extern const u_int sym__vt_10CSdfReader[6] __asm__("_vt$10CSdfReader");
#endif
static u_int sym_nH_1050[1] __asm__("nH.1050");
extern u_int sym__13CSceneManager_m_nCurrentTick[1] __asm__("_13CSceneManager$m_nCurrentTick");
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__13CSceneManager_m_pSceneReader[2] __asm__("_13CSceneManager$m_pSceneReader") __attribute__((aligned(16)));
#else
extern u_int sym__13CSceneManager_m_pSceneReader[1] __asm__("_13CSceneManager$m_pSceneReader");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__13CSceneManager_m_pSpriteManager[2] __asm__("_13CSceneManager$m_pSpriteManager") __attribute__((aligned(16)));
#else
extern u_int sym__13CSceneManager_m_pSpriteManager[1] __asm__("_13CSceneManager$m_pSpriteManager");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__13CSceneManager_m_pTexManager[2] __asm__("_13CSceneManager$m_pTexManager") __attribute__((aligned(16)));
#else
extern u_int sym__13CSceneManager_m_pTexManager[1] __asm__("_13CSceneManager$m_pTexManager");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__13CSceneManager_m_pLightManager[2] __asm__("_13CSceneManager$m_pLightManager") __attribute__((aligned(16)));
#else
extern u_int sym__13CSceneManager_m_pLightManager[1] __asm__("_13CSceneManager$m_pLightManager");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__13CSceneManager_m_pCamera[2] __asm__("_13CSceneManager$m_pCamera") __attribute__((aligned(16)));
#else
extern u_int sym__13CSceneManager_m_pCamera[1] __asm__("_13CSceneManager$m_pCamera");
#endif

/* .data 2060 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 4120 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__13CSceneManager_m_motionArray[1030] __asm__("_13CSceneManager$m_motionArray") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__13CSceneManager_m_motionArray[515] __asm__("_13CSceneManager$m_motionArray") = {
    0
};
#endif
/* .data 2060 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32776 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__13CSceneManager_m_modelArray[8196] __asm__("_13CSceneManager$m_modelArray") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__13CSceneManager_m_modelArray[515] __asm__("_13CSceneManager$m_modelArray") = {
    0
};
#endif
/* .data 2060 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 4112 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__13CSceneManager_m_objArray[1036] __asm__("_13CSceneManager$m_objArray") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__13CSceneManager_m_objArray[515] __asm__("_13CSceneManager$m_objArray") = {
    0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 80 B */
const struct __dw2_vte sym__vt_13CSceneManager[10] __asm__("_vt$13CSceneManager") = {
    { 0, 0, __tf13CSceneManager }, { 0, 0, sym____13CSceneManager },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__13CSceneManagerss },
    { 0, 0, Clear__13CSceneManager }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__13CSceneManager },
    { 0, 0, RenderScene__13CSceneManagerPUi }, { 0, 0, CreateFromSdfReader__13CSceneManager }
};
#else
/* .rodata 80 B */
const u_int sym__vt_13CSceneManager[20] __asm__("_vt$13CSceneManager") = {
    0x00000000, (u_int)__tf13CSceneManager, 0x00000000, (u_int)sym____13CSceneManager,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__13CSceneManagerss,
    0x00000000, (u_int)Clear__13CSceneManager, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__13CSceneManager,
    0x00000000, (u_int)RenderScene__13CSceneManagerPUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 24 B */
const struct __dw2_vte sym__vt_10CSdfReader[3] __asm__("_vt$10CSdfReader") = {
    { 0, 0, __tf10CSdfReader }, { 0, 0, sym____10CSdfReader },
    { 0, 0, Clear__10CSdfReader }
};
#else
/* .rodata 24 B */
const u_int sym__vt_10CSdfReader[6] __asm__("_vt$10CSdfReader") = {
    0x00000000, (u_int)__tf10CSdfReader, 0x00000000, (u_int)sym____10CSdfReader,
    0x00000000, (u_int)Clear__10CSdfReader
};
#endif
/* .sdata 4 B */
static u_int sym_nH_1050[1] __asm__("nH.1050") = {
    0x000000e0
};
/* .sdata 4 B */
u_int sym__13CSceneManager_m_nCurrentTick[1] __asm__("_13CSceneManager$m_nCurrentTick") = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__13CSceneManager_m_pSceneReader[2] __asm__("_13CSceneManager$m_pSceneReader") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__13CSceneManager_m_pSceneReader[1] __asm__("_13CSceneManager$m_pSceneReader") = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__13CSceneManager_m_pSpriteManager[2] __asm__("_13CSceneManager$m_pSpriteManager") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__13CSceneManager_m_pSpriteManager[1] __asm__("_13CSceneManager$m_pSpriteManager") = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__13CSceneManager_m_pTexManager[2] __asm__("_13CSceneManager$m_pTexManager") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__13CSceneManager_m_pTexManager[1] __asm__("_13CSceneManager$m_pTexManager") = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__13CSceneManager_m_pLightManager[2] __asm__("_13CSceneManager$m_pLightManager") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__13CSceneManager_m_pLightManager[1] __asm__("_13CSceneManager$m_pLightManager") = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__13CSceneManager_m_pCamera[2] __asm__("_13CSceneManager$m_pCamera") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__13CSceneManager_m_pCamera[1] __asm__("_13CSceneManager$m_pCamera") = {
    0
};
#endif
/* __ti13CSceneManager (.sbss, 8 B): emitted by the compiler (C++ type_info node or exception frame table) */
#if DW2_REGION == DW2_REGION_FR
/* 0x3e240c .rodata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *const anon_3e240c[] = { __tf7CCamera };
#else
const u_int anon_3e240c[] = { (u_int)__tf7CCamera };
#endif
/* 0x3e2414 .rodata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *const anon_3e2414[] = { sym____7CCamera };
#else
const u_int anon_3e2414[] = { (u_int)sym____7CCamera };
#endif
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e223c .rodata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *const anon_3e223c[] = { __tf7CCamera };
#else
const u_int anon_3e223c[] = { (u_int)__tf7CCamera };
#endif
/* 0x3e2244 .rodata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *const anon_3e2244[] = { sym____7CCamera };
#else
const u_int anon_3e2244[] = { (u_int)sym____7CCamera };
#endif
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e0c4d .rodata 3 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0c4d[] = { 0xda, 0x2c, 0x00 };   /* "\332," */
/* 0x3e0c54 .rodata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *const anon_3e0c54[] = { sym____7CCamera };
#else
const u_int anon_3e0c54[] = { (u_int)sym____7CCamera };
#endif
#elif DW2_REGION >= DW2_REGION_US
/* 0x3dd30c .rodata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *const anon_3dd30c[] = { __tf7CCamera };
#else
const u_int anon_3dd30c[] = { (u_int)__tf7CCamera };
#endif
/* 0x3dd314 .rodata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *const anon_3dd314[] = { sym____7CCamera };
#else
const u_int anon_3dd314[] = { (u_int)sym____7CCamera };
#endif
#else
/* 0x3b6e1c .rodata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *const anon_3b6e1c[] = { __tf7CCamera };
#else
const u_int anon_3b6e1c[] = { (u_int)__tf7CCamera };
#endif
/* 0x3b6e24 .rodata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *const anon_3b6e24[] = { sym____7CCamera };
#else
const u_int anon_3b6e24[] = { (u_int)sym____7CCamera };
#endif
#endif
