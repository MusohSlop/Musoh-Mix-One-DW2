/* Data of 368_kprintf.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;

extern u_char serialPutchar[];

static u_int count[1];
static u_int _putchar[1];
static u_char linebuf[128];

/* 0x3a4a38 .data 4 B */
static u_int count[1] = {
    0
};
/* 0x3a4a3c .data 4 B */
static u_int _putchar[1] = {
    (u_int)serialPutchar
};
/* 0x472040 .bss 128 B, size from next symbol */
static u_char linebuf[128];
