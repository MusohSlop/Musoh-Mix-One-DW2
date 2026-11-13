#ifndef DW2_374_IOPRESET_H
#define DW2_374_IOPRESET_H
/* iopreset.c (Sony EE libkernel, IOP reset/sync). Profile: -G0, cc 2.9-ee-990721, as 2.9-ee-991111a. */
extern unsigned int sceSifGetReg(unsigned int);
extern unsigned int sceSifSetReg(unsigned int, unsigned int);
extern int sceTtyInit(void);

#endif
