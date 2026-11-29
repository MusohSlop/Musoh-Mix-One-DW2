/* Data of 248_eecdvd.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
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

/* .data 16 B */
static u_int __ps2_libinfo__[4] = {
#if DW2_REGION >= DW2_REGION_EU
    0x49497350, 0x6362696c, 0x20647664, 0x30333531
#else
    0x49497350, 0x6362696c, 0x20647664, 0x30313531
#endif
};
/* .data 4 B */
u_int CD_debug[1] = {
    0
};
/* .data 4 B */
static u_int cb_thid[1] = {
    0
};
/* .data 4 B */
u_int ncmd_semid[1] = {
    0xffffffff
};
/* .data 4 B */
u_int scmd_semid[1] = {
    0xffffffff
};
/* .data 4 B */
u_int cb_semid[1] = {
    0xffffffff
};
/* .data 4 B */
u_int c_cb_sem[1] = {
    0
};
/* .data 4 B */
static u_int _sf_bind[1] = {
    0xffffffff
};
/* .data 4 B */
static u_int _rd_bind[1] = {
    0xffffffff
};
/* .data 4 B */
static u_int _ncmd_bind[1] = {
    0xffffffff
};
/* .data 4 B */
static u_int _scmd_bind[1] = {
    0xffffffff
};
/* .data 4 B */
static u_int _scmd_dr_bind[1] = {
    0xffffffff
};
/* .data 4 B */
static u_int _scmd_bk_bind[1] = {
    0xffffffff
};
/* .data 4 B */
static u_int _it_bind[1] = {
    0xffffffff
};
/* .data 4 B */
u_int sceCdCbfunc[1] = {
    0
};
/* .data 4 B */
u_int sceCdCbfunc_num[1] = {
    0
};
/* .data 4 B */
u_int sceCdCbfunc_number[1] = {
    0
};
/* .data 4 B */
u_int dum_mode[1] = {
    0
};
/* .bss 8 B, size from next symbol */
static u_char my_thid[8];
/* .bss 48 B, size from next symbol */
static u_char my_th_info[48];
/* .bss 72 B, size from next symbol */
static u_char cb_tp[72];
/* .bss 96 B, size from next symbol */
static u_char ncmdrdata[96];
/* .bss 352 B, size from next symbol */
static u_char _sf_data[352];
/* .bss 64 B, size from next symbol */
static u_char sfrdata[64];
/* .bss 40 B, size from next symbol */
static u_char cdrd[40];
/* .bss 88 B, size from next symbol */
static u_char cdrdsf[88];
/* .bss 192 B, size from next symbol */
static u_char _rd_intr_data[192];
/* .bss 64 B, size from next symbol */
static u_char _rd_data[64];
/* .bss 16 B, size from next symbol */
static u_char _Read_cur_pos[16];
/* .bss 48 B, size from next symbol */
static u_char _gt_data[48];
/* .bss 2064 B, size from next symbol */
static u_char tocbf[2064];
/* .bss 48 B, size from next symbol */
static u_char _lbn_prm[48];
/* .bss 1056 B, size from next symbol */
static u_char scmdrdata[1056];
/* .bss 40 B, size from next symbol */
static u_char cdrc[40];
/* .bss 40 B, size from next symbol */
static u_char cdit[40];
/* .bss 40 B, size from next symbol */
static u_char cddr[40];
/* .bss 40 B, size from next symbol */
static u_char cddr1[40];
/* .bss 40 B, size from next symbol */
static u_char cdbk[40];
/* .bss 40 B, size from next symbol */
static u_char cddr2[40];
/* .bss 16 B, size from next symbol */
static u_char _i_mode[16];
/* .bss 16 B, size from next symbol */
static u_char _dr_mode[16];
/* .bss 16 B, size from next symbol */
static u_char ilinkdt[16];
/* .bss 16 B, size from next symbol */
static u_char TrayReq[16];
/* .bss 48 B, size from next symbol */
static u_char _rs_data[48];
