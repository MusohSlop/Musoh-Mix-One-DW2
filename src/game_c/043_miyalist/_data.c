/* Data of 043_miyalist.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int EvrobLiveID[50];
extern u_int ViewRotForEffect[4];
extern u_int ViewRotMatForEffLight[16];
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

/* .data 200 B */
u_int EvrobLiveID[50] = {
    0
};
/* .data 16 B */
u_int ViewRotForEffect[4] = {
    0
};
/* .data 64 B */
u_int ViewRotMatForEffLight[16] = {
    0
};
/* i.207 (.sbss, 4 B): function-local static, defined by its function source */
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
