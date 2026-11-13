#ifndef DW2_030_GOBCON_H
#define DW2_030_GOBCON_H
/* Shared declarations for /home/asuzuki/act3/sc/gobcon.c (TU 030). Names are reconstructions;
   offsets are evidenced by the original code. */

typedef struct Gobject {
    struct Gobject *prev;       /* 0x00 */
    struct Gobject *next;       /* 0x04 */
    void *pobj;                 /* 0x08 Pobject number, then its address (SetPobjAddr) */
    unsigned short id;          /* 0x0c */
    unsigned char tail[146];
} Gobject;                      /* 0xa0 */

typedef struct Pobject {
    struct Pobject *prev;       /* 0x00 */
    struct Pobject *next;       /* 0x04 */
    unsigned short id;          /* 0x08 */
    unsigned short no;          /* 0x0a */
    unsigned char tail[132];
} Pobject;                      /* 0x90 */

typedef struct Sobject {
    struct Sobject *prev;       /* 0x00 */
    struct Sobject *next;       /* 0x04 */
} Sobject;

extern Gobject *pGobjHead, *pGobjTail;
extern Pobject *pPobjHead, *pPobjTail;
extern Sobject *pSobjHead, *pSobjTail;

#endif
