#ifndef DW2_063_EVEFCTY_H
#define DW2_063_EVEFCTY_H
#include "ee_macros.h"
typedef struct EventVector {float v[4];} EventVector __attribute__((aligned(16)));
typedef struct EventModel {unsigned char prefix[28];unsigned int flags;EventVector position;} EventModel;
typedef struct EventManager {unsigned char prefix[0x6d0];int type;} EventManager;
typedef struct EventEffect {
 unsigned char prefix[0x160];EventVector position;
 unsigned char gap170[0x86];unsigned short alpha;unsigned char gap1f8[4];unsigned short life,fade_count,unused200,mode;
 unsigned short frame,start,end,delay,tick,width,height;
 unsigned char gap212[14];EventVector velocity,parameters,direction;
 EventModel *target;
} EventEffect;
extern int g_bEventNow;
extern int g_IsStgEfctEvent(void);
extern EventManager *g_EventGetManagerPtr(void);
extern void UnlinkList(EventEffect*),Setsheet_objST(EventEffect*);
extern void GetViewPos(EventVector*),GetViewAtp(EventVector*);
extern void sceVu0Normalize(EventVector*,const EventVector*);
extern void sceVu0ScaleVector(EventVector*,const EventVector*,float);
extern void *g_pFogStage;
#endif
