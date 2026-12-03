/* Data of 020_stage.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int no_color0[4];
extern u_int no_ambient[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Fog_inf[16] __attribute__((aligned(16)));
#else
extern u_int Fog_inf[6];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Object_shadow[14340] __attribute__((aligned(16)));
#else
extern u_int Object_shadow[7168];
#endif
extern u_int Brief_stgenv[24];
extern u_int Stg_tex0_buff[180];
extern u_int Draw_cell[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Pinf[16] __attribute__((aligned(16)));
#else
extern u_int Pinf[5];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Stg_basep[2] __attribute__((aligned(16)));
#else
extern u_int Stg_basep[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Stg_objp[2] __attribute__((aligned(16)));
#else
extern u_int Stg_objp[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Stg_free_objp[2] __attribute__((aligned(16)));
#else
extern u_int Stg_free_objp[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Stg_brief_objp[2] __attribute__((aligned(16)));
#else
extern u_int Stg_brief_objp[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Stg_tanip[2] __attribute__((aligned(16)));
#else
extern u_int Stg_tanip[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Stg_vanip[2] __attribute__((aligned(16)));
#else
extern u_int Stg_vanip[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Briefing_objp[2] __attribute__((aligned(16)));
#else
extern u_int Briefing_objp[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Stg_texinfp[2] __attribute__((aligned(16)));
#else
extern u_int Stg_texinfp[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int Stg_wtrp[2] __attribute__((aligned(16)));
#else
extern u_int Stg_wtrp[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pGob_tr[2] __attribute__((aligned(16)));
#else
extern u_int pGob_tr[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pGob_tr_tmp[2] __attribute__((aligned(16)));
#else
extern u_int pGob_tr_tmp[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pEvent_flags[2] __attribute__((aligned(16)));
#else
extern u_int pEvent_flags[1];
#endif
extern u_int Blk_num[1];
extern u_int Boxpot_cnt[1];

/* .data 16 B */
u_int no_color0[4] = {
    0
};
/* .data 16 B */
u_int no_ambient[4] = {
    0x3f666666, 0x3f666666, 0x3f666666
};
/* .data 24 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Fog_inf[16] __attribute__((aligned(16))) = {
    0
};
#else
u_int Fog_inf[6] = {
    0
};
#endif
/* .data 28672 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 28928 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Object_shadow[14340] __attribute__((aligned(16))) = {
    0
};
#else
u_int Object_shadow[7168] = {
    0
};
#endif
/* .data 96 B */
u_int Brief_stgenv[24] = {
    0
};
/* .data 720 B */
u_int Stg_tex0_buff[180] = {
    0
};
/* .data 16 B */
u_int Draw_cell[4] = {
    0
};
/* .data 20 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Pinf[16] __attribute__((aligned(16))) = {
    0
};
#else
u_int Pinf[5] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Stg_basep[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Stg_basep[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Stg_objp[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Stg_objp[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Stg_free_objp[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Stg_free_objp[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Stg_brief_objp[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Stg_brief_objp[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Stg_tanip[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Stg_tanip[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Stg_vanip[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Stg_vanip[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Briefing_objp[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Briefing_objp[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Stg_texinfp[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Stg_texinfp[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int Stg_wtrp[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int Stg_wtrp[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pGob_tr[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pGob_tr[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pGob_tr_tmp[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pGob_tr_tmp[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pEvent_flags[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pEvent_flags[1] = {
    0
};
#endif
/* .sdata 4 B */
u_int Blk_num[1] = {
    0
};
/* .sdata 4 B */
u_int Boxpot_cnt[1] = {
    0
};
