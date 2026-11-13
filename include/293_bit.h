#ifndef DW2_293_BIT_H
#define DW2_293_BIT_H
/* Shared declarations for Sony libmpeg bit.c (TU 293): bitstream reader. */

typedef unsigned char u_char;
typedef unsigned int u_int;
typedef unsigned long u_long;   /* 64-bit on the EE */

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
