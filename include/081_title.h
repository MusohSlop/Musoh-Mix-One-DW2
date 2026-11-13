#ifndef DW2_081_TITLE_H
#define DW2_081_TITLE_H
/* title.c: title screen, crystal menu. */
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
extern void TITLE_CrystalInOut(int disp, int in);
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
extern void msSeOnMenu(int id, int volume);
#endif
