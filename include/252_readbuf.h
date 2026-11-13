#ifndef DW2_252_READBUF_H
#define DW2_252_READBUF_H
/* Profile: cc 2.9-ee-990721 (kpmReadBufBeginGet only matches with it), as 2.9-ee-991111a.
   readbuf.c: stream read buffer of the Sony PS2 MPEG sample player (ezmovie), kpm-prefixed by Koei. */
#define BFF_SIZE 0x8000
typedef struct {
    unsigned char data[BFF_SIZE];  /* 0x0000 */
    int put;                       /* 0x8000 */
    int count;                     /* 0x8004 */
    int size;                      /* 0x8008 */
} ReadBuf;

#endif
