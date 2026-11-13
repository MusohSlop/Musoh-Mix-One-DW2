#ifndef DW2_053_ENDING_H
#define DW2_053_ENDING_H
/* ending.c: staff roll stills and the Koei logo. Layouts only as far as this file's functions use them. */

typedef struct sceVif1Packet { unsigned int *pBase; unsigned int *pCur; unsigned int pad[6]; } sceVif1Packet;
typedef unsigned int u_long128 __attribute__((mode(TI)));

/* Koei logo packets, double buffered by frame. */
typedef struct KLPacket {
    u_long128 logo[2][10];
    u_long128 back[2][10];
    u_long128 tile[2][2][9];
} KLPacket;

extern sceVif1Packet gVif1Packet[];
extern KLPacket *klp;
void sceVif1PkRef(sceVif1Packet *packet, void *address, unsigned int size, unsigned int opt1, unsigned int opt2, unsigned int flag);

#endif
