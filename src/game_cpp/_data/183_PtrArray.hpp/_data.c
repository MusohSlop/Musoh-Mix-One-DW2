/* Data of 183_PtrArray.hpp (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;

extern u_char AddTextureFromDIB__15CTextureManagerPCc[];
extern u_char AddTextureFromFTX__15CTextureManagerPUI80[];
extern u_char Clear__15CTextureManager[];
extern u_char Init__15CTextureManagerii[];
extern u_char __tf15CTextureManager[];
extern u_char sym____15CTextureManager[] __asm__("_$_15CTextureManager");

extern const u_int sym__vt_15CTextureManager[12] __asm__("_vt$15CTextureManager");

/* 0x3b7250 .rodata 48 B */
const u_int sym__vt_15CTextureManager[12] __asm__("_vt$15CTextureManager") = {
    0x00000000, (u_int)__tf15CTextureManager, 0x00000000, (u_int)sym____15CTextureManager,
    0x00000000, (u_int)Init__15CTextureManagerii, 0x00000000, (u_int)Clear__15CTextureManager,
    0x00000000, (u_int)AddTextureFromFTX__15CTextureManagerPUI80, 0x00000000, (u_int)AddTextureFromDIB__15CTextureManagerPCc
};
/* __ti15CTextureManager (.sbss, 8 B at 0x3bcf88): emitted by the compiler (C++ type_info node or exception frame table) */
