/* libvifpk.c (Sony EE SDK, VIF1 packet builders), TUs 230_libvifpk.c .. 246_libvifpk.c:
 * one function per object file in the original link (see config/tu_map.json).
 * Library build profile: --compiler-version 2.9-ee-990721 --assembler-version 2.9-ee-991111a
 * --small-data 8 (same as libgifpk/libdma; see include/220_libgifpk.h). */
#ifndef LIBVIFPK_230_H
#define LIBVIFPK_230_H

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
	u_int *pCurrent;
	u_long128 *pBase;
	u_long128 *pDmaTag;
	u_int *pVifCode;
	u_int numlen;
	u_int pad11;
	u_int pad12;
	u_int pad13;
} sceVif1Packet;

void sceVif1PkInit(sceVif1Packet *pPacket, u_long128 *pBase);
void sceVif1PkReset(sceVif1Packet *pPacket);
u_int *sceVif1PkTerminate(sceVif1Packet *pPacket);
void sceVif1PkCnt(sceVif1Packet *pPacket, u_int flag);
void sceVif1PkRef(sceVif1Packet *pPacket, u_long128 *addr, u_int size, u_int opt1, u_int opt2, u_int flag);
void sceVif1PkEnd(sceVif1Packet *pPacket, u_int flag);
void sceVif1PkOpenUpkCode(sceVif1Packet *pPacket, u_short vuaddr, u_int upkcmd, u_int cl, u_int wl);
void sceVif1PkCloseUpkCode(sceVif1Packet *pPacket);
void sceVif1PkOpenDirectCode(sceVif1Packet *pPacket, int flag);
void sceVif1PkCloseDirectCode(sceVif1Packet *pPacket);
u_int *sceVif1PkReserve(sceVif1Packet *pPacket, u_int count);
void sceVif1PkAlign(sceVif1Packet *pPacket, u_int bit, u_int pos);
void sceVif1PkAddCode(sceVif1Packet *pPacket, u_int code);
void sceVif1PkAddDataN(sceVif1Packet *pPacket, u_int *data, u_int n);
void sceVif1PkAddUpkData32(sceVif1Packet *pPacket, u_int data);
void sceVif1PkAddUpkData32N(sceVif1Packet *pPacket, u_int *data, u_int n);
void sceVif1PkAddDirectDataN(sceVif1Packet *pPacket, u_long128 *data, u_int n);

#endif
