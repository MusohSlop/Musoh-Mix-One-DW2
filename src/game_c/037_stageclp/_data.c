/* Data of 037_stageclp.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int SCRNCLIP2[16];
extern u_int GsWCMATRIX1[16];
extern u_int GsWCMATRIX2[16];
extern u_int Far_plus[1];
extern u_int Stg_drw_cnt[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int NowDtLink[2] __attribute__((aligned(16)));
#else
extern u_int NowDtLink[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int StLink[2] __attribute__((aligned(16)));
#else
extern u_int StLink[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int StSciLink[2] __attribute__((aligned(16)));
#else
extern u_int StSciLink[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int BsSciLink[2] __attribute__((aligned(16)));
#else
extern u_int BsSciLink[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int BsStLink[2] __attribute__((aligned(16)));
#else
extern u_int BsStLink[1];
#endif

/* .data 64 B */
u_int SCRNCLIP2[16] = {
    0
};
/* .data 64 B */
u_int GsWCMATRIX1[16] = {
    0
};
/* .data 64 B */
u_int GsWCMATRIX2[16] = {
    0
};
/* .sdata 4 B */
u_int Far_plus[1] = {
    0
};
/* .sdata 4 B */
u_int Stg_drw_cnt[1] = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int NowDtLink[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int NowDtLink[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int StLink[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int StLink[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int StSciLink[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int StSciLink[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int BsSciLink[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int BsSciLink[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int BsStLink[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int BsStLink[1] = {
    0
};
#endif
