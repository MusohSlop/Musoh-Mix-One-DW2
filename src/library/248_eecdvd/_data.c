/* Data of 248_eecdvd.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int __ps2_libinfo__[4];
extern u_int CD_debug[1];
static u_int cb_thid[1];
extern u_int ncmd_semid[1];
extern u_int scmd_semid[1];
extern u_int cb_semid[1];
extern u_int c_cb_sem[1];
static u_int _sf_bind[1];
static u_int _rd_bind[1];
static u_int _ncmd_bind[1];
static u_int _scmd_bind[1];
static u_int _scmd_dr_bind[1];
static u_int _scmd_bk_bind[1];
static u_int _it_bind[1];
extern u_int sceCdCbfunc[1];
extern u_int sceCdCbfunc_num[1];
extern u_int sceCdCbfunc_number[1];
extern u_int dum_mode[1];
static u_char my_thid[8];
static u_char my_th_info[48];
static u_char cb_tp[72];
static u_char ncmdrdata[96];
static u_char _sf_data[352];
static u_char sfrdata[64];
static u_char cdrd[40];
static u_char cdrdsf[88];
static u_char _rd_intr_data[192];
static u_char _rd_data[64];
static u_char _Read_cur_pos[16];
static u_char _gt_data[48];
static u_char tocbf[2064];
static u_char _lbn_prm[48];
static u_char scmdrdata[1056];
static u_char cdrc[40];
static u_char cdit[40];
static u_char cddr[40];
static u_char cddr1[40];
static u_char cdbk[40];
static u_char cddr2[40];
static u_char _i_mode[16];
static u_char _dr_mode[16];
static u_char ilinkdt[16];
static u_char TrayReq[16];
static u_char _rs_data[48];

/* 0x3a24e0 .data 16 B */
static u_int __ps2_libinfo__[4] = {
    0x49497350, 0x6362696c, 0x20647664, 0x30313531
};
/* 0x3a24f0 .data 4 B */
u_int CD_debug[1] = {
    0
};
/* 0x3a24f4 .data 4 B */
static u_int cb_thid[1] = {
    0
};
/* 0x3a24f8 .data 4 B */
u_int ncmd_semid[1] = {
    0xffffffff
};
/* 0x3a24fc .data 4 B */
u_int scmd_semid[1] = {
    0xffffffff
};
/* 0x3a2500 .data 4 B */
u_int cb_semid[1] = {
    0xffffffff
};
/* 0x3a2504 .data 4 B */
u_int c_cb_sem[1] = {
    0
};
/* 0x3a2508 .data 4 B */
static u_int _sf_bind[1] = {
    0xffffffff
};
/* 0x3a250c .data 4 B */
static u_int _rd_bind[1] = {
    0xffffffff
};
/* 0x3a2510 .data 4 B */
static u_int _ncmd_bind[1] = {
    0xffffffff
};
/* 0x3a2514 .data 4 B */
static u_int _scmd_bind[1] = {
    0xffffffff
};
/* 0x3a2518 .data 4 B */
static u_int _scmd_dr_bind[1] = {
    0xffffffff
};
/* 0x3a251c .data 4 B */
static u_int _scmd_bk_bind[1] = {
    0xffffffff
};
/* 0x3a2520 .data 4 B */
static u_int _it_bind[1] = {
    0xffffffff
};
/* 0x3a2524 .data 4 B */
u_int sceCdCbfunc[1] = {
    0
};
/* 0x3a2528 .data 4 B */
u_int sceCdCbfunc_num[1] = {
    0
};
/* 0x3a252c .data 4 B */
u_int sceCdCbfunc_number[1] = {
    0
};
/* 0x3a2530 .data 4 B */
u_int dum_mode[1] = {
    0
};
/* 0x46e180 .bss 8 B, size from next symbol */
static u_char my_thid[8];
/* 0x46e188 .bss 48 B, size from next symbol */
static u_char my_th_info[48];
/* 0x46e1b8 .bss 72 B, size from next symbol */
static u_char cb_tp[72];
/* 0x46e200 .bss 96 B, size from next symbol */
static u_char ncmdrdata[96];
/* 0x46e260 .bss 352 B, size from next symbol */
static u_char _sf_data[352];
/* 0x46e3c0 .bss 64 B, size from next symbol */
static u_char sfrdata[64];
/* 0x46e400 .bss 40 B, size from next symbol */
static u_char cdrd[40];
/* 0x46e428 .bss 88 B, size from next symbol */
static u_char cdrdsf[88];
/* 0x46e480 .bss 192 B, size from next symbol */
static u_char _rd_intr_data[192];
/* 0x46e540 .bss 64 B, size from next symbol */
static u_char _rd_data[64];
/* 0x46e580 .bss 16 B, size from next symbol */
static u_char _Read_cur_pos[16];
/* 0x46e590 .bss 48 B, size from next symbol */
static u_char _gt_data[48];
/* 0x46e5c0 .bss 2064 B, size from next symbol */
static u_char tocbf[2064];
/* 0x46edd0 .bss 48 B, size from next symbol */
static u_char _lbn_prm[48];
/* 0x46ee00 .bss 1056 B, size from next symbol */
static u_char scmdrdata[1056];
/* 0x46f220 .bss 40 B, size from next symbol */
static u_char cdrc[40];
/* 0x46f248 .bss 40 B, size from next symbol */
static u_char cdit[40];
/* 0x46f270 .bss 40 B, size from next symbol */
static u_char cddr[40];
/* 0x46f298 .bss 40 B, size from next symbol */
static u_char cddr1[40];
/* 0x46f2c0 .bss 40 B, size from next symbol */
static u_char cdbk[40];
/* 0x46f2e8 .bss 40 B, size from next symbol */
static u_char cddr2[40];
/* 0x46f310 .bss 16 B, size from next symbol */
static u_char _i_mode[16];
/* 0x46f320 .bss 16 B, size from next symbol */
static u_char _dr_mode[16];
/* 0x46f330 .bss 16 B, size from next symbol */
static u_char ilinkdt[16];
/* 0x46f340 .bss 16 B, size from next symbol */
static u_char TrayReq[16];
/* 0x46f350 .bss 48 B, size from next symbol */
static u_char _rs_data[48];
