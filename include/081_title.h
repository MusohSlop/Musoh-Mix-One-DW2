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
#endif
