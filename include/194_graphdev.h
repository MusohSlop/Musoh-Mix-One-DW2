/* graphdev.c (Sony EE SDK libgraph), TUs 194_graphdev.c .. 214_graphdev.c: one function per
 * object file in the original link (config/tu_map.json).
 * Build profile: --compiler-version 2.9-ee-990721 --small-data 8 (sceGsVersion/sceGsInterMode are
 * gp-relative), assembler 2.9-ee-991111a or 2.10-ee-001003-1 per unit (2.10 where the original has
 * a volatile GS register store in the jr delay slot). GS privileged registers are memory-mapped
 * hardware written through volatile pointers (eeregs.h). */
#ifndef GRAPHDEV_194_H
#define GRAPHDEV_194_H

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned char u_char;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
	unsigned long SCAX0:11; unsigned long pad11:5;
	unsigned long SCAX1:11; unsigned long pad27:5;
	unsigned long SCAY0:11; unsigned long pad43:5;
	unsigned long SCAY1:11; unsigned long pad59:5;
} sceGsScissor;

typedef struct {
	u_long pmode;
	u_long smode2;
	u_long dispfb;
	u_long display;
	u_long bgcolor;
} sceGsDispEnv;

typedef struct {
	u_long frame1; u_long frame1addr;
	u_long zbuf1; u_long zbuf1addr;
	u_long xyoffset1; u_long xyoffset1addr;
	sceGsScissor scissor1; u_long scissor1addr;
	u_long prmodecont; u_long prmodecontaddr;
	u_long colclamp; u_long colclampaddr;
	u_long dthe; u_long dtheaddr;
	u_long test1; u_long test1addr;
} sceGsDrawEnv1;

typedef struct {
	u_long frame2; u_long frame2addr;
	u_long zbuf2; u_long zbuf2addr;
	u_long xyoffset2; u_long xyoffset2addr;
	sceGsScissor scissor2; u_long scissor2addr;
	u_long prmodecont; u_long prmodecontaddr;
	u_long colclamp; u_long colclampaddr;
	u_long dthe; u_long dtheaddr;
	u_long test2; u_long test2addr;
} sceGsDrawEnv2;

typedef struct { u_long data[12]; } sceGsClear;
typedef struct { u_long tag[2]; } sceGifTag;

typedef struct {
	sceGsDispEnv disp[2];
	sceGifTag giftag0;
	sceGsDrawEnv1 draw0;
	sceGsClear clear0;
	sceGifTag giftag1;
	sceGsDrawEnv1 draw1;
	sceGsClear clear1;
} sceGsDBuff;

typedef struct {
	sceGsDispEnv disp[2];
	sceGifTag giftag0;
	sceGsDrawEnv1 draw01;
	sceGsDrawEnv2 draw02;
	sceGsClear clear0;
	sceGifTag giftag1;
	sceGsDrawEnv1 draw11;
	sceGsDrawEnv2 draw12;
	sceGsClear clear1;
} sceGsDBuffDc;

extern short sceGsVersion;
extern short sceGsInterMode;
extern short sceGsFFMode;

#define GS_REG(off) (*(volatile u_long *)(0x12000000 + (off)))

void sceGsPutDispEnv(sceGsDispEnv *disp);
int sceGsPutDrawEnv(sceGifTag *giftag);

#endif
