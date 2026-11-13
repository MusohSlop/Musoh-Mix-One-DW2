#ifndef DW2_287_PACK_H
#define DW2_287_PACK_H
/* Shared declarations for Sony libmpeg pack.c (TU 287): PSS demultiplexer. */
#include "288_mpeg.h"

typedef struct {
    u_long id;          /* 0x00 */
    u_long mask;        /* 0x08 */
} _StrMap;
extern _StrMap _strmap[10];

extern int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *buf, int bufsize);
/* bit.c reader state (same layout as include/293_bit.h, which repeats the base typedefs) */
typedef struct {
    u_long bits;        /* 0x00 bit buffer, MSB first */
    u_char *start;      /* 0x08 */
    u_char *cur;        /* 0x0c */
    u_int n;            /* 0x10 valid bits in buffer */
    long total;         /* 0x18 bits consumed */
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

#endif
