/* Data of 289_init.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _buffbase[1];
extern u_int _sprtag[1];
extern u_int _refBlockp[1];
extern u_int _theSceMpeg[1];
extern u_int _bsDatap[1];
static u_char _sprtagdata[512];
static u_char _bstag[2064];

/* 0x3bcb30 .sdata 4 B */
static u_int _buffbase[1] = {
    0x70000000
};
/* 0x3bcb34 .sdata 4 B */
u_int _sprtag[1] = {
    (u_int)_sprtagdata
};
/* 0x3bcb38 .sdata 4 B */
u_int _refBlockp[1] = {
    0x70003600
};
/* 0x3bcb3c .sdata 4 B */
u_int _theSceMpeg[1] = {
    0
};
/* 0x3bcb40 .sdata 4 B */
u_int _bsDatap[1] = {
    0
};
/* 0x471200 .bss 512 B */
static u_char _sprtagdata[512];
/* 0x471400 .bss 2064 B */
static u_char _bstag[2064];
