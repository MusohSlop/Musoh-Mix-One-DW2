/* Data of 323_mallocr.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int __malloc_av_[258];
extern u_int __malloc_trim_threshold[2];
extern u_int __malloc_top_pad[2];
extern u_int __malloc_sbrk_base[1];
extern u_int __malloc_max_sbrked_mem[2];
extern u_int __malloc_max_total_mem[2];
extern u_int __malloc_current_mallinfo[10];

/* .data 1032 B */
u_int __malloc_av_[258] = {
    0x00000000, 0x00000000, (u_int)__malloc_av_, (u_int)__malloc_av_,
    (u_int)__malloc_av_ + 0x8, (u_int)__malloc_av_ + 0x8, (u_int)__malloc_av_ + 0x10, (u_int)__malloc_av_ + 0x10,
    (u_int)__malloc_av_ + 0x18, (u_int)__malloc_av_ + 0x18, (u_int)__malloc_av_ + 0x20, (u_int)__malloc_av_ + 0x20,
    (u_int)__malloc_av_ + 0x28, (u_int)__malloc_av_ + 0x28, (u_int)__malloc_av_ + 0x30, (u_int)__malloc_av_ + 0x30,
    (u_int)__malloc_av_ + 0x38, (u_int)__malloc_av_ + 0x38, (u_int)__malloc_av_ + 0x40, (u_int)__malloc_av_ + 0x40,
    (u_int)__malloc_av_ + 0x48, (u_int)__malloc_av_ + 0x48, (u_int)__malloc_av_ + 0x50, (u_int)__malloc_av_ + 0x50,
    (u_int)__malloc_av_ + 0x58, (u_int)__malloc_av_ + 0x58, (u_int)__malloc_av_ + 0x60, (u_int)__malloc_av_ + 0x60,
    (u_int)__malloc_av_ + 0x68, (u_int)__malloc_av_ + 0x68, (u_int)__malloc_av_ + 0x70, (u_int)__malloc_av_ + 0x70,
    (u_int)__malloc_av_ + 0x78, (u_int)__malloc_av_ + 0x78, (u_int)__malloc_av_ + 0x80, (u_int)__malloc_av_ + 0x80,
    (u_int)__malloc_av_ + 0x88, (u_int)__malloc_av_ + 0x88, (u_int)__malloc_av_ + 0x90, (u_int)__malloc_av_ + 0x90,
    (u_int)__malloc_av_ + 0x98, (u_int)__malloc_av_ + 0x98, (u_int)__malloc_av_ + 0xa0, (u_int)__malloc_av_ + 0xa0,
    (u_int)__malloc_av_ + 0xa8, (u_int)__malloc_av_ + 0xa8, (u_int)__malloc_av_ + 0xb0, (u_int)__malloc_av_ + 0xb0,
    (u_int)__malloc_av_ + 0xb8, (u_int)__malloc_av_ + 0xb8, (u_int)__malloc_av_ + 0xc0, (u_int)__malloc_av_ + 0xc0,
    (u_int)__malloc_av_ + 0xc8, (u_int)__malloc_av_ + 0xc8, (u_int)__malloc_av_ + 0xd0, (u_int)__malloc_av_ + 0xd0,
    (u_int)__malloc_av_ + 0xd8, (u_int)__malloc_av_ + 0xd8, (u_int)__malloc_av_ + 0xe0, (u_int)__malloc_av_ + 0xe0,
    (u_int)__malloc_av_ + 0xe8, (u_int)__malloc_av_ + 0xe8, (u_int)__malloc_av_ + 0xf0, (u_int)__malloc_av_ + 0xf0,
    (u_int)__malloc_av_ + 0xf8, (u_int)__malloc_av_ + 0xf8, (u_int)__malloc_av_ + 0x100, (u_int)__malloc_av_ + 0x100,
    (u_int)__malloc_av_ + 0x108, (u_int)__malloc_av_ + 0x108, (u_int)__malloc_av_ + 0x110, (u_int)__malloc_av_ + 0x110,
    (u_int)__malloc_av_ + 0x118, (u_int)__malloc_av_ + 0x118, (u_int)__malloc_av_ + 0x120, (u_int)__malloc_av_ + 0x120,
    (u_int)__malloc_av_ + 0x128, (u_int)__malloc_av_ + 0x128, (u_int)__malloc_av_ + 0x130, (u_int)__malloc_av_ + 0x130,
    (u_int)__malloc_av_ + 0x138, (u_int)__malloc_av_ + 0x138, (u_int)__malloc_av_ + 0x140, (u_int)__malloc_av_ + 0x140,
    (u_int)__malloc_av_ + 0x148, (u_int)__malloc_av_ + 0x148, (u_int)__malloc_av_ + 0x150, (u_int)__malloc_av_ + 0x150,
    (u_int)__malloc_av_ + 0x158, (u_int)__malloc_av_ + 0x158, (u_int)__malloc_av_ + 0x160, (u_int)__malloc_av_ + 0x160,
    (u_int)__malloc_av_ + 0x168, (u_int)__malloc_av_ + 0x168, (u_int)__malloc_av_ + 0x170, (u_int)__malloc_av_ + 0x170,
    (u_int)__malloc_av_ + 0x178, (u_int)__malloc_av_ + 0x178, (u_int)__malloc_av_ + 0x180, (u_int)__malloc_av_ + 0x180,
    (u_int)__malloc_av_ + 0x188, (u_int)__malloc_av_ + 0x188, (u_int)__malloc_av_ + 0x190, (u_int)__malloc_av_ + 0x190,
    (u_int)__malloc_av_ + 0x198, (u_int)__malloc_av_ + 0x198, (u_int)__malloc_av_ + 0x1a0, (u_int)__malloc_av_ + 0x1a0,
    (u_int)__malloc_av_ + 0x1a8, (u_int)__malloc_av_ + 0x1a8, (u_int)__malloc_av_ + 0x1b0, (u_int)__malloc_av_ + 0x1b0,
    (u_int)__malloc_av_ + 0x1b8, (u_int)__malloc_av_ + 0x1b8, (u_int)__malloc_av_ + 0x1c0, (u_int)__malloc_av_ + 0x1c0,
    (u_int)__malloc_av_ + 0x1c8, (u_int)__malloc_av_ + 0x1c8, (u_int)__malloc_av_ + 0x1d0, (u_int)__malloc_av_ + 0x1d0,
    (u_int)__malloc_av_ + 0x1d8, (u_int)__malloc_av_ + 0x1d8, (u_int)__malloc_av_ + 0x1e0, (u_int)__malloc_av_ + 0x1e0,
    (u_int)__malloc_av_ + 0x1e8, (u_int)__malloc_av_ + 0x1e8, (u_int)__malloc_av_ + 0x1f0, (u_int)__malloc_av_ + 0x1f0,
    (u_int)__malloc_av_ + 0x1f8, (u_int)__malloc_av_ + 0x1f8, (u_int)__malloc_av_ + 0x200, (u_int)__malloc_av_ + 0x200,
    (u_int)__malloc_av_ + 0x208, (u_int)__malloc_av_ + 0x208, (u_int)__malloc_av_ + 0x210, (u_int)__malloc_av_ + 0x210,
    (u_int)__malloc_av_ + 0x218, (u_int)__malloc_av_ + 0x218, (u_int)__malloc_av_ + 0x220, (u_int)__malloc_av_ + 0x220,
    (u_int)__malloc_av_ + 0x228, (u_int)__malloc_av_ + 0x228, (u_int)__malloc_av_ + 0x230, (u_int)__malloc_av_ + 0x230,
    (u_int)__malloc_av_ + 0x238, (u_int)__malloc_av_ + 0x238, (u_int)__malloc_av_ + 0x240, (u_int)__malloc_av_ + 0x240,
    (u_int)__malloc_av_ + 0x248, (u_int)__malloc_av_ + 0x248, (u_int)__malloc_av_ + 0x250, (u_int)__malloc_av_ + 0x250,
    (u_int)__malloc_av_ + 0x258, (u_int)__malloc_av_ + 0x258, (u_int)__malloc_av_ + 0x260, (u_int)__malloc_av_ + 0x260,
    (u_int)__malloc_av_ + 0x268, (u_int)__malloc_av_ + 0x268, (u_int)__malloc_av_ + 0x270, (u_int)__malloc_av_ + 0x270,
    (u_int)__malloc_av_ + 0x278, (u_int)__malloc_av_ + 0x278, (u_int)__malloc_av_ + 0x280, (u_int)__malloc_av_ + 0x280,
    (u_int)__malloc_av_ + 0x288, (u_int)__malloc_av_ + 0x288, (u_int)__malloc_av_ + 0x290, (u_int)__malloc_av_ + 0x290,
    (u_int)__malloc_av_ + 0x298, (u_int)__malloc_av_ + 0x298, (u_int)__malloc_av_ + 0x2a0, (u_int)__malloc_av_ + 0x2a0,
    (u_int)__malloc_av_ + 0x2a8, (u_int)__malloc_av_ + 0x2a8, (u_int)__malloc_av_ + 0x2b0, (u_int)__malloc_av_ + 0x2b0,
    (u_int)__malloc_av_ + 0x2b8, (u_int)__malloc_av_ + 0x2b8, (u_int)__malloc_av_ + 0x2c0, (u_int)__malloc_av_ + 0x2c0,
    (u_int)__malloc_av_ + 0x2c8, (u_int)__malloc_av_ + 0x2c8, (u_int)__malloc_av_ + 0x2d0, (u_int)__malloc_av_ + 0x2d0,
    (u_int)__malloc_av_ + 0x2d8, (u_int)__malloc_av_ + 0x2d8, (u_int)__malloc_av_ + 0x2e0, (u_int)__malloc_av_ + 0x2e0,
    (u_int)__malloc_av_ + 0x2e8, (u_int)__malloc_av_ + 0x2e8, (u_int)__malloc_av_ + 0x2f0, (u_int)__malloc_av_ + 0x2f0,
    (u_int)__malloc_av_ + 0x2f8, (u_int)__malloc_av_ + 0x2f8, (u_int)__malloc_av_ + 0x300, (u_int)__malloc_av_ + 0x300,
    (u_int)__malloc_av_ + 0x308, (u_int)__malloc_av_ + 0x308, (u_int)__malloc_av_ + 0x310, (u_int)__malloc_av_ + 0x310,
    (u_int)__malloc_av_ + 0x318, (u_int)__malloc_av_ + 0x318, (u_int)__malloc_av_ + 0x320, (u_int)__malloc_av_ + 0x320,
    (u_int)__malloc_av_ + 0x328, (u_int)__malloc_av_ + 0x328, (u_int)__malloc_av_ + 0x330, (u_int)__malloc_av_ + 0x330,
    (u_int)__malloc_av_ + 0x338, (u_int)__malloc_av_ + 0x338, (u_int)__malloc_av_ + 0x340, (u_int)__malloc_av_ + 0x340,
    (u_int)__malloc_av_ + 0x348, (u_int)__malloc_av_ + 0x348, (u_int)__malloc_av_ + 0x350, (u_int)__malloc_av_ + 0x350,
    (u_int)__malloc_av_ + 0x358, (u_int)__malloc_av_ + 0x358, (u_int)__malloc_av_ + 0x360, (u_int)__malloc_av_ + 0x360,
    (u_int)__malloc_av_ + 0x368, (u_int)__malloc_av_ + 0x368, (u_int)__malloc_av_ + 0x370, (u_int)__malloc_av_ + 0x370,
    (u_int)__malloc_av_ + 0x378, (u_int)__malloc_av_ + 0x378, (u_int)__malloc_av_ + 0x380, (u_int)__malloc_av_ + 0x380,
    (u_int)__malloc_av_ + 0x388, (u_int)__malloc_av_ + 0x388, (u_int)__malloc_av_ + 0x390, (u_int)__malloc_av_ + 0x390,
    (u_int)__malloc_av_ + 0x398, (u_int)__malloc_av_ + 0x398, (u_int)__malloc_av_ + 0x3a0, (u_int)__malloc_av_ + 0x3a0,
    (u_int)__malloc_av_ + 0x3a8, (u_int)__malloc_av_ + 0x3a8, (u_int)__malloc_av_ + 0x3b0, (u_int)__malloc_av_ + 0x3b0,
    (u_int)__malloc_av_ + 0x3b8, (u_int)__malloc_av_ + 0x3b8, (u_int)__malloc_av_ + 0x3c0, (u_int)__malloc_av_ + 0x3c0,
    (u_int)__malloc_av_ + 0x3c8, (u_int)__malloc_av_ + 0x3c8, (u_int)__malloc_av_ + 0x3d0, (u_int)__malloc_av_ + 0x3d0,
    (u_int)__malloc_av_ + 0x3d8, (u_int)__malloc_av_ + 0x3d8, (u_int)__malloc_av_ + 0x3e0, (u_int)__malloc_av_ + 0x3e0,
    (u_int)__malloc_av_ + 0x3e8, (u_int)__malloc_av_ + 0x3e8, (u_int)__malloc_av_ + 0x3f0, (u_int)__malloc_av_ + 0x3f0,
    (u_int)__malloc_av_ + 0x3f8, (u_int)__malloc_av_ + 0x3f8
};
/* .data 8 B */
u_int __malloc_trim_threshold[2] = {
    0x00020000
};
/* .data 8 B */
u_int __malloc_top_pad[2] = {
    0
};
/* .data 4 B */
u_int __malloc_sbrk_base[1] = {
    0xffffffff
};
/* .data 8 B */
u_int __malloc_max_sbrked_mem[2] = {
    0
};
/* .data 8 B */
u_int __malloc_max_total_mem[2] = {
    0
};
/* .data 40 B */
u_int __malloc_current_mallinfo[10] = {
    0
};
