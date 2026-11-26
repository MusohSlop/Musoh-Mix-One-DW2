#ifndef DW2_081_TITLE_H
#define DW2_081_TITLE_H
/* title.c: title screen, crystal menu. */
#include "region.h"

/* Region differences (SLUS_200.79 against SLPM_620.05):
 * - TitleCrystalDisp gains a third crystal set (2: models i + 5), so "no crystals" moves from 2 to 3;
 * - TITLE_CrystalInOut takes a third argument that flips the y of the two-crystal ring;
 * - the mode menu confirms with Cross (0x4000) instead of Circle (0x2000), offers a Free Mode
 *   continue (title step 4) and leaves the title with step 5 instead of 3;
 * - main modes: Free Mode 6 -> 7, Options 7 -> 9 (Musou Mode stays 4, title 3). */
#if DW2_REGION >= DW2_REGION_US
#define TITLE_CRYSTAL_OFF       3       /* TitleCrystalDisp: no crystals drawn */
#define TITLE_PAD_DECIDE        0x4000  /* Cross */
#define TITLE_STEP_FINISHED     5       /* TITLE_Main step: leave the title */
#define TITLE_MAIN_FREE_PLAY    7
#define TITLE_MAIN_OPTIONS      9
#define TITLE_CRYSTAL_INOUT(disp, in) TITLE_CrystalInOut(disp, in, 0)
#else
#define TITLE_CRYSTAL_OFF       2
#define TITLE_PAD_DECIDE        0x2000  /* Circle */
#define TITLE_STEP_FINISHED     3
#define TITLE_MAIN_FREE_PLAY    6
#define TITLE_MAIN_OPTIONS      7
#define TITLE_CRYSTAL_INOUT(disp, in) TITLE_CrystalInOut(disp, in)
#endif
typedef float TVec4[4] __attribute__((aligned(16)));

/* title.c file statics (resolved by name through .mdebug) */
extern int TitleCrystalDisp;        /* .sdata 0x3bc7cc */
extern int TitleCrystalSelect;      /* .sdata 0x3bc7d0 */
extern int TitleCrystalTimer;       /* .sdata 0x3bc7d4 */
extern TVec4 TitleCrystalDefRot;    /* .data  0x384080 */
extern int TitleCrystalOnOff[3];    /* .bss   0x46d6b0 */
extern TVec4 TitleCrystalRot;       /* .bss   0x46d6c0 */
extern TVec4 TitleCrystalPos[3];    /* .bss   0x46d6d0 */
extern TVec4 TitleCrystalCol[3];    /* .bss   0x46d700 */

extern void CRYSTAL_ClearCrystal(int index);
extern void CRYSTAL_SetCrystal(int index, int model, float *position, float *rotation, float *color);
extern void CRYSTAL_Draw(void);
extern void TITLE_VSync(void);
#if DW2_REGION >= DW2_REGION_US
extern void TITLE_CrystalInOut(int disp, int in, int flip);
#else
extern void TITLE_CrystalInOut(int disp, int in);
#endif
extern void TITLE_CrystalDecide(int disp);
extern int TitleWorldTimer;          /* .sdata: frames without input on the mode menu */
/* volatile: written asynchronously by main_callback (0x200c40), the VBlank handler installed
 * with AddIntcHandler(2, main_callback, 0) at 0x201188 (sd to pad_data/pad_tr there). */
extern volatile unsigned long pad_data, pad_tr;
/* Game status / save image (memcard.c MUSOU_SAVE, 8096 bytes); only the byte read here is named. */
typedef struct TitleGameStatus {
    unsigned char head[0x15f1];
    unsigned char saved;        /* 0x15f1: a save exists (Continue offered) */
    unsigned char tail[8096 - 0x15f2];
} TitleGameStatus;
extern TitleGameStatus gstatus;
#if DW2_REGION >= DW2_REGION_US
/* US only: gstatus2 (0x380270, 153648 bytes, just before gstatus); only the two bytes the mode
 * menu reads are named (lbu at 0x2cb324 and 0x2cb35c). */
typedef struct TitleGameStatus2 {
    unsigned char head[0x12c01];
    unsigned char musou_saved;  /* 0x12c01: Musou Mode continue offered as well */
    unsigned char mid[0x25811 - 0x12c02];
    unsigned char free_saved;   /* 0x25811: Free Mode continue offered */
    unsigned char tail[153648 - 0x25812];
} TitleGameStatus2;
extern TitleGameStatus2 gstatus2;
#endif
extern void msSeOnMenu(int id, int volume);
#endif
