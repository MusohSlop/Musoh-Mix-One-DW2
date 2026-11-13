#ifndef DW2_259_KOEIADS_H
#define DW2_259_KOEIADS_H
/* Shared declarations for Koei koeiads.c (TU 259): EE side of the ADPCM stream IOP RPC server. */
#include "258_kessound.h"

extern int giKoeiAdsStatus;

extern int kadsWaitRpcReady(int wait);
extern int kadsRemote(int wait, int fno, int size);
extern void kadsSifEndFunc(void *data);

#endif
