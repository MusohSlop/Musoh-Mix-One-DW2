#ifndef DW2_287_PACK_H
#define DW2_287_PACK_H
/* Shared declarations for Sony libmpeg pack.c (TU 287): PSS demultiplexer. */
#include "288_mpeg.h"

typedef struct {
    u_long id;          /* 0x00 */
    u_long mask;        /* 0x08 */
} _StrMap;
extern _StrMap _strmap[10];

/* registered stream callback (sys->wbuf, sys->i48 entries, at most 64), 24 bytes */
typedef struct {
    u_long id;          /* 0x00 */
    u_long mask;        /* 0x08 */
    sceMpegCallback func; /* 0x10 */
    void *data;         /* 0x14 */
} _StrEntry;
extern u_long _type2id(int type, int ch);
extern int _id2type(int *type, int *ch, u_long id);

extern int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *buf, int bufsize);
/* bit.c reader state (same layout as include/293_bit.h, which repeats the base typedefs) */
typedef struct {
    u_long bits;        /* 0x00 bit buffer, MSB first */
    u_char *start;      /* 0x08 */
    u_char *cur;        /* 0x0c */
    u_int n;            /* 0x10 valid bits in buffer */
    u_long total;       /* 0x18 bits consumed (unsigned: sltu against the byte limit in sceMpegDemuxPssRing) */
    u_char *top;        /* 0x20 ring top */
    u_char *end;        /* 0x24 ring end */
    int size;           /* 0x28 ring size */
} _sysbit;
extern void _sysbitInit(_sysbit *bp, u_char *start, u_char *top, int size);
extern int _sysbitNext(_sysbit *bp, int n);
extern void _sysbitFlush(_sysbit *bp, int n);
extern int _sysbitGet(_sysbit *bp, int n);
extern int _sysbitMarker(_sysbit *bp);
extern void _sysbitJump(_sysbit *bp, int bytes);
extern u_char *_sysbitPtr(_sysbit *bp, int bits);

typedef struct {
    u_int muxRate;      /* 0x00 */
    u_int scr;          /* 0x04 SCR bits 31..0 */
    u_int scr32;        /* 0x08 SCR bit 32 */
    int hasSystemHeader; /* 0x0c */
} _PackHeader;
extern int _system_header(_sysbit *bp, _PackHeader *ph);
extern int _pack_header(_sysbit *bp, _PackHeader *ph);

/* one PES packet as parsed by _PES_packet (bit positions are relative to the _sysbit start) */
typedef struct {
    u_long id;          /* 0x00 stream id << 32 | sub-stream bits */
    int len;            /* 0x08 PES_packet_length */
    int i0c;            /* 0x0c */
    long pts;           /* 0x10 */
    long dts;           /* 0x18 */
    int dataPos;        /* 0x20 bit position of the payload */
    int dataLen;        /* 0x24 payload bytes */
    int hdrPos;         /* 0x28 bit position of the packet header */
} _PESPacket;           /* 0x30 */
extern int _PES_packet(_sysbit *bp, _PESPacket *pes);

#endif
