/* libdma.c (Sony EE SDK DMA controller library), TU 215_libdma.c.
 * Library build profile: --compiler-version 2.9-ee-990721 --assembler-version 2.9-ee-991111a
 * --small-data 8 (sceDmaDebugMode is gp-relative; memclr's short loop carries the 991111a nop padding).
 * DMAC registers are memory-mapped hardware (asynchronous writer: the DMA controller itself);
 * they are accessed through volatile pointers exactly as the SDK's eeregs.h DGET_/DPUT_ macros do. */
#ifndef LIBDMA_215_H
#define LIBDMA_215_H

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned char u_char;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

extern int printf(const char *, ...);

/* eestruct.h */
typedef struct {
	unsigned DIR:1;
	unsigned p0:1;
	unsigned MOD:2;
	unsigned ASP:2;
	unsigned TTE:1;
	unsigned TIE:1;
	unsigned STR:1;
	unsigned p1:7;
	unsigned TAG:16;
} tD_CHCR;

typedef struct _sceDmaTag {
	u_short qwc;
	u_char mark;
	u_char id;
	struct _sceDmaTag *next;
	u_int p[2];
} sceDmaTag __attribute__((aligned(16)));

typedef struct {
	tD_CHCR chcr;	u_int p0[3];
	void *madr;	u_int p1[3];
	u_int qwc;	u_int p2[3];
	sceDmaTag *tadr;	u_int p3[3];
	void *as0;	u_int p4[3];
	void *as1;	u_int p5[3];
	u_int pad[8];
	void *sadr;	u_int p6[3];
} sceDmaChan;

typedef struct {
	u_char sts;
	u_char std;
	u_char mfd;
	u_char rcyc;
	u_short express;
	u_short notify;
	u_short sqwc;
	u_short tqwc;
	void *rbadr;
	u_int rbmsk;
} sceDmaEnv;

/* eeregs.h */
#define D_CTRL ((volatile u_int *)0x1000e000)
#define D_STAT ((volatile u_int *)0x1000e010)
#define D_PCR  ((volatile u_int *)0x1000e020)
#define D_SQWC ((volatile u_int *)0x1000e030)
#define D_RBSR ((volatile u_int *)0x1000e040)
#define D_RBOR ((volatile u_int *)0x1000e050)
#define D_STADR ((volatile u_int *)0x1000e060)
#define DGET_D_CTRL() (*D_CTRL)
#define DPUT_D_CTRL(x) (*D_CTRL = (x))
#define DGET_D_STAT() (*D_STAT)
#define DPUT_D_STAT(x) (*D_STAT = (x))
#define DGET_D_PCR() (*D_PCR)
#define DPUT_D_PCR(x) (*D_PCR = (x))
#define DGET_D_SQWC() (*D_SQWC)
#define DPUT_D_SQWC(x) (*D_SQWC = (x))
#define DGET_D_RBSR() (*D_RBSR)
#define DPUT_D_RBSR(x) (*D_RBSR = (x))
#define DGET_D_RBOR() (*D_RBOR)
#define DPUT_D_RBOR(x) (*D_RBOR = (x))
#define DGET_D_STADR() (*D_STADR)
#define DPUT_D_STADR(x) (*D_STADR = (x))

extern sceDmaChan *dch[10];
extern sceDmaEnv sceDmaCurrentEnv;
extern int sceDmaDebugMode;

int sceDmaReset(int mode);
int sceDmaPutEnv(sceDmaEnv *env);
sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env);
sceDmaChan *sceDmaGetChan(int id);

/* Word views of channel registers that the waiting loops poll (hardware updates them). */
#define D_CHCR_STR_M 0x00000100
#define DMA_CHCR_W(d) (*(volatile u_int *)&(d)->chcr)
#define DMA_MADR_W(d) (*(volatile u_int *)&(d)->madr)

/* Inlined into every waiting loop of libdma.c: force-stop a channel that did not terminate. */
static __inline__ void dma_force_stop(sceDmaChan *d)
{
	tD_CHCR chcr = d->chcr, n;

	if (chcr.STR) {
		do {
			n = chcr;
			n.STR = 0;
			chcr = n;
		} while (chcr.STR);
		d->chcr = n;
	}
}

#endif
