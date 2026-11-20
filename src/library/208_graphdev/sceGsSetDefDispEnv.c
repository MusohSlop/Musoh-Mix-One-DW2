#include "194_graphdev.h"

extern int printf(const char *, ...);
extern short sceGsOutMode;
/* FAKEMATCH: the mode words are read through a one-field struct view. The struct access has
   alias set 0, so each mode load stays after the preceding display-register store (pmode,
   dispfb) as in the original, while CSE still reuses the InterMode word. */
struct GsModeWord { short value; };
#define GS_MODE(name) (((struct GsModeWord *)&(name))->value)

#define SCE_GS_SET_PMODE(en1, en2, mmod, amod, slbg, alp) \
	((u_long)(en1) | ((u_long)(en2) << 1) | ((u_long)(1) << 2) | ((u_long)(mmod) << 5) | \
	 ((u_long)(amod) << 6) | ((u_long)(slbg) << 7) | ((u_long)(alp) << 8))
#define SCE_GS_SET_DISPFB(fbp, fbw, psm, dbx, dby) \
	(((u_long)(psm) << 15) | (u_long)(fbp) | ((u_long)(fbw) << 9) | \
	 ((u_long)(dbx) << 32) | ((u_long)(dby) << 43))
/* DISPLAY packing with the terms in the order the original associates them: the
   frame-mode height conditional sits next to the innermost term, so fold distributes it
   over the whole OR chain (both arms OR the saved fields after the branch). */
#define SCE_GS_SET_DISPLAY(dx, dy, magh, magv, dw, dh) \
	(((u_long)(magh) << 23) | ((u_long)(magv) << 27) | ((u_long)(dh) << 44) | \
	 (u_long)(dx) | ((u_long)(dy) << 12) | ((u_long)(dw) << 32))

/* Horizontal magnification written out at each use, as an expression macro: CSE keeps one div
   per arm but each of the three divisions leaves its own div_trap. The second and third traps
   anti-depend on the first (memory flush), so mips.md prints nothing for them, but in sched2 they
   still take issue slots and chain the first trap's priority to 6: it ties the dy andi and wins on
   insn order, so the trap is issued right after the div as in the original. */
#define MAGH ((2560 + w - 1) / w)

void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy)
{
	disp->pmode = SCE_GS_SET_PMODE(0, 1, 1, 1, 0, 0);
	if (GS_MODE(sceGsInterMode)) {
		if (GS_MODE(sceGsFFMode))
			disp->smode2 = 3;
		else
			disp->smode2 = 1;
	} else {
		disp->smode2 = 2;
	}
	disp->dispfb = SCE_GS_SET_DISPFB(0, ((w + 63) >> 6) & 0x3f, psm & 0xf, 0, 0);
	if (GS_MODE(sceGsOutMode) == 2) {
		if (GS_MODE(sceGsInterMode) == 1) {
			disp->display = SCE_GS_SET_DISPLAY(((u_long)(dx * MAGH) + 636) & 0xfff, (50 + dy) & 0xfff,
				MAGH - 1, 0, MAGH * w - 1, (GS_MODE(sceGsFFMode) ? h * 2 : h) - 1);
		} else {
			disp->display = SCE_GS_SET_DISPLAY(((u_long)(dx * MAGH) + 636) & 0xfff, (25 + dy) & 0xfff,
				MAGH - 1, 0, MAGH * w - 1, h - 1);
		}
	} else if (GS_MODE(sceGsOutMode) == 3) {
		if (GS_MODE(sceGsInterMode) == 1) {
			disp->display = SCE_GS_SET_DISPLAY(((u_long)(dx * MAGH) + 676) & 0xfff, (72 + dy) & 0xfff,
				MAGH - 1, 0, MAGH * w - 1, (GS_MODE(sceGsFFMode) ? h * 2 : h) - 1);
		} else {
			disp->display = SCE_GS_SET_DISPLAY(((u_long)(dx * MAGH) + 676) & 0xfff, (36 + dy) & 0xfff,
				MAGH - 1, 0, MAGH * w - 1, h - 1);
		}
	} else {
		printf("sceGsDefDispEnv:Not support displaymode for %d!!\n", GS_MODE(sceGsOutMode));
	}
	disp->bgcolor = 0;
}
