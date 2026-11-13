/* libgifpk.c (Sony EE SDK, GIF packet builders), TUs 220_libgifpk.c .. 229_libgifpk.c:
 * one function per object file in the original link (see config/tu_map.json).
 * Library build profile (established on libdma/libgifpk/libvifpk tiny functions, lib wave L1):
 *   --compiler-version 2.9-ee-990721 --assembler-version 2.9-ee-991111a --small-data 8
 * (the 991111-family assembler pads short loops with nops; 990721 cc1 + 991111a as reproduces
 *  the original padding; 991111 cc1 does not).
 * Style note: the SDK writes through the packet member (*pPacket->pCurrent++ = ...); with
 * type-based aliasing the u_int stores do not force reloads of the u_int* member. */
#ifndef LIBGIFPK_220_H
#define LIBGIFPK_220_H

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
	u_int *pCurrent;
	u_long128 *pBase;
	u_long128 *pDmaTag;
	u_long *pGifTag;
} sceGifPacket;

void sceGifPkInit(sceGifPacket *pPacket, u_long128 *pBase);
void sceGifPkReset(sceGifPacket *pPacket);
u_int *sceGifPkTerminate(sceGifPacket *pPacket);
void sceGifPkCnt(sceGifPacket *pPacket, u_int opt1, u_int opt2, u_int flag);
void sceGifPkRef(sceGifPacket *pPacket, u_long128 *addr, u_int size, u_int opt1, u_int opt2, u_int flag);
void sceGifPkEnd(sceGifPacket *pPacket, u_int opt1, u_int opt2, u_int flag);
u_int *sceGifPkReserve(sceGifPacket *pPacket, u_int count);
void sceGifPkOpenGifTag(sceGifPacket *pPacket, u_long128 gifTag);
void sceGifPkCloseGifTag(sceGifPacket *pPacket);
void sceGifPkAddGsDataN(sceGifPacket *pPacket, u_long *data, u_int n);

#endif
