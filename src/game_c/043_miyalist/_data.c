/* Data of 043_miyalist.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int EvrobLiveID[100] __attribute__((aligned(16)));
#else
extern u_int EvrobLiveID[50];
#endif
extern u_int ViewRotForEffect[4];
extern u_int ViewRotMatForEffLight[16];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: the lists' pointers are 8 bytes (getList.c: the pools, the tops and ends; ZsortEffectObj 800 pointers) */
static u_char SheetObjStack[8] __attribute__((aligned(8)));
static u_char TopOfSheetObj[8] __attribute__((aligned(8)));
static u_char EndOfSheetObj[8] __attribute__((aligned(8)));
static u_char EffectObjStack[8] __attribute__((aligned(8)));
static u_char TopOfEffectObj[8] __attribute__((aligned(8)));
static u_char EndOfEffectObj[8] __attribute__((aligned(8)));
static u_char EffLightObjStack[8] __attribute__((aligned(8)));
static u_char TopOfEffLightObj[8] __attribute__((aligned(8)));
static u_char EndOfEffLightObj[8] __attribute__((aligned(8)));
static u_char Vu1PartObjStack[8] __attribute__((aligned(8)));
static u_char TopOfVu1PartObj[8] __attribute__((aligned(8)));
static u_char EndOfVu1PartObj[8] __attribute__((aligned(8)));
static u_char ContObjStack[8] __attribute__((aligned(8)));
static u_char TopOfContObj[8] __attribute__((aligned(8)));
static u_char EndOfContObj[8] __attribute__((aligned(8)));
static u_char EvrobObjStack[8] __attribute__((aligned(8)));
static u_char TopOfEvrobObj[8] __attribute__((aligned(8)));
static u_char EndOfEvrobObj[8] __attribute__((aligned(8)));
static u_char EvContObjStack[8] __attribute__((aligned(8)));
static u_char TopOfEvContObj[8] __attribute__((aligned(8)));
static u_char EndOfEvContObj[8] __attribute__((aligned(8)));
static u_char ZsortEffectObj[6400] __attribute__((aligned(8)));
#else
static u_char SheetObjStack[4];
static u_char TopOfSheetObj[4];
static u_char EndOfSheetObj[4];
static u_char EffectObjStack[4];
static u_char TopOfEffectObj[4];
static u_char EndOfEffectObj[4];
static u_char EffLightObjStack[4];
static u_char TopOfEffLightObj[4];
static u_char EndOfEffLightObj[4];
static u_char Vu1PartObjStack[4];
static u_char TopOfVu1PartObj[4];
static u_char EndOfVu1PartObj[4];
static u_char ContObjStack[4];
static u_char TopOfContObj[4];
static u_char EndOfContObj[4];
static u_char EvrobObjStack[4];
static u_char TopOfEvrobObj[4];
static u_char EndOfEvrobObj[4];
static u_char EvContObjStack[4];
static u_char TopOfEvContObj[4];
static u_char EndOfEvContObj[4];
static u_char ZsortEffectObj[3200];
#endif

/* .data 200 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 400 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int EvrobLiveID[100] __attribute__((aligned(16))) = {
    0
};
#else
u_int EvrobLiveID[50] = {
    0
};
#endif
/* .data 16 B */
u_int ViewRotForEffect[4] = {
    0
};
/* .data 64 B */
u_int ViewRotMatForEffLight[16] = {
    0
};
/* i.207 (.sbss, 4 B): function-local static, defined by its function source */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: the lists' pointers are 8 bytes (getList.c: the pools, the tops and ends; ZsortEffectObj 800 pointers) */
/* .sbss 4 B, size from next symbol */
static u_char SheetObjStack[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char TopOfSheetObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EndOfSheetObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EffectObjStack[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char TopOfEffectObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EndOfEffectObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EffLightObjStack[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char TopOfEffLightObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EndOfEffLightObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char Vu1PartObjStack[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char TopOfVu1PartObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EndOfVu1PartObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char ContObjStack[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char TopOfContObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EndOfContObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EvrobObjStack[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char TopOfEvrobObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EndOfEvrobObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EvContObjStack[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char TopOfEvContObj[8] __attribute__((aligned(8)));
/* .sbss 4 B, size from next symbol */
static u_char EndOfEvContObj[8] __attribute__((aligned(8)));
/* .bss 3200 B, size from next symbol */
static u_char ZsortEffectObj[6400] __attribute__((aligned(8)));
#else
/* .sbss 4 B, size from next symbol */
static u_char SheetObjStack[4];
/* .sbss 4 B, size from next symbol */
static u_char TopOfSheetObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EndOfSheetObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EffectObjStack[4];
/* .sbss 4 B, size from next symbol */
static u_char TopOfEffectObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EndOfEffectObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EffLightObjStack[4];
/* .sbss 4 B, size from next symbol */
static u_char TopOfEffLightObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EndOfEffLightObj[4];
/* .sbss 4 B, size from next symbol */
static u_char Vu1PartObjStack[4];
/* .sbss 4 B, size from next symbol */
static u_char TopOfVu1PartObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EndOfVu1PartObj[4];
/* .sbss 4 B, size from next symbol */
static u_char ContObjStack[4];
/* .sbss 4 B, size from next symbol */
static u_char TopOfContObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EndOfContObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EvrobObjStack[4];
/* .sbss 4 B, size from next symbol */
static u_char TopOfEvrobObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EndOfEvrobObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EvContObjStack[4];
/* .sbss 4 B, size from next symbol */
static u_char TopOfEvContObj[4];
/* .sbss 4 B, size from next symbol */
static u_char EndOfEvContObj[4];
/* .bss 3200 B, size from next symbol */
static u_char ZsortEffectObj[3200];
#endif
