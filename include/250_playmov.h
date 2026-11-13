#ifndef DW2_250_PLAYMOV_H
#define DW2_250_PLAYMOV_H
/* playmov.c: Koei movie player main (koeiPlayMovie) around the Sony ezmovie sample.
   Profile: -G8 (pPlayMovWork, iStrMode), cc 2.9-ee-990721, as 2.9-ee-991111a. */
#include "254_videodec.h"
extern int RotateThreadReadyQueue(int);
extern int initAll(int, int, int, unsigned char, int (*)(void), int, int);
extern int readMpeg(int, VideoDec *, ReadBuf *, int);
extern void termAll(void);
extern void kpmSwitchThread(void);
extern int iStrMode;
extern int TerminateThread(int);
extern int DeleteThread(int);
extern int DisableIntc(int);
extern int RemoveIntcHandler(int, int);
extern int kpmVideoDecDelete(VideoDec *);
extern void kpmAudioDecDelete(AudioDec *);
extern int sceCdStStop(void);
extern int sceSifFreeIopHeap(void *);
extern void free(void *);
extern void koeiAdsHostTransTerm(void);

#endif
