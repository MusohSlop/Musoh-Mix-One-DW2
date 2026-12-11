/* Data of 357_mprec.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static const u_int p05[4];
extern const u_int __mprec_tens[50];
extern const u_int __mprec_bigtens[10];
extern const u_int __mprec_tinytens[10];

/* .rodata 16 B, size from next symbol */
static const u_int p05[4] = {
    0x00000005, 0x00000019, 0x0000007d
};
/* p05.27 (.rodata, 12 B): function-local static, defined by its function source */
/* .rodata 200 B */
const u_int __mprec_tens[50] = {
    0x00000000, 0x3ff00000, 0x00000000, 0x40240000,
    0x00000000, 0x40590000, 0x00000000, 0x408f4000,
    0x00000000, 0x40c38800, 0x00000000, 0x40f86a00,
    0x00000000, 0x412e8480, 0x00000000, 0x416312d0,
    0x00000000, 0x4197d784, 0x00000000, 0x41cdcd65,
    0x20000000, 0x4202a05f, 0xe8000000, 0x42374876,
    0xa2000000, 0x426d1a94, 0xe5400000, 0x42a2309c,
    0x1e900000, 0x42d6bcc4, 0x26340000, 0x430c6bf5,
    0x37e08000, 0x4341c379, 0x85d8a000, 0x43763457,
    0x674ec800, 0x43abc16d, 0x60913d00, 0x43e158e4,
    0x78b58c40, 0x4415af1d, 0xd6e2ef50, 0x444b1ae4,
    0x064dd592, 0x4480f0cf, 0xc7e14af6, 0x44b52d02,
    0x79d99db4, 0x44ea7843
};
/* .rodata 40 B */
const u_int __mprec_bigtens[10] = {
    0x37e08000, 0x4341c379, 0xb5056e17, 0x4693b8b5,
    0xe93ff9f5, 0x4d384f03, 0xf9301d32, 0x5a827748,
    0x7f73bf3c, 0x75154fdd
};
/* .rodata 40 B */
const u_int __mprec_tinytens[10] = {
    0x97d889bc, 0x3c9cd2b2, 0xd5a8a733, 0x3949f623,
    0x44f4a73d, 0x32a50ffd, 0xcf8c979d, 0x255bba08,
    0x64ac6f43, 0x0ac80628
};
