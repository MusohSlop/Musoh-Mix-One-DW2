#ifndef DW2_063_EVEFCTY_H
#define DW2_063_EVEFCTY_H
/* Shared types for /home/asuzuki/act3/sc/evefcty.c (stage/event weather effects).
   Consolidated from the SDK-assisted drafts (slot-E E422/E425 types). */
#include "ee_macros.h"

typedef unsigned long long EffectTexture;
typedef struct EventVector {float v[4];} EventVector __attribute__((aligned(16)));
typedef EventVector EffectVector;

typedef struct EventModel {unsigned char prefix[28];unsigned int flags;EventVector position;} EventModel;
typedef struct EventManager {unsigned char prefix[0x6d0];int type;} EventManager;
typedef struct SplashSource {unsigned char prefix[0x30];EffectVector direction,position;} SplashSource;

/* Sheet object (getList(2) sprite) as used by the weather / event effects. */
typedef struct SplashSheet {
 unsigned char prefix[0x160];EffectVector position;
 unsigned char gap170[0x48];float rotation;
 unsigned char gap1bc[0x24];EffectVector scale;unsigned short state;
 unsigned char gap1f2[4];unsigned short alpha;unsigned char gap1f8[4];unsigned short life,fade_count,unused200,mode;
 unsigned short frame,start,end,delay,tick,width,height;
 unsigned char gap212[14];EffectVector velocity,parameters,direction;
 EventModel *target;unsigned char gap254[4];float height_override;unsigned char gap25c[4];
 void(*update)(struct SplashSheet*),(*draw)(struct SplashSheet*);
} SplashSheet;
typedef SplashSheet EventEffect;

extern int g_bEventNow;
extern int g_IsStgEfctEvent(void);
extern EventManager *g_EventGetManagerPtr(void);
extern void UnlinkList(SplashSheet*),Setsheet_objST(SplashSheet*);
extern void GetViewPos(EffectVector*),GetViewAtp(EffectVector*);
extern void sceVu0Normalize(EffectVector*,const EffectVector*);
extern void sceVu0ScaleVector(EffectVector*,const EffectVector*,float);
extern void *g_pFogStage;
extern SplashSheet *getList(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_sheet_obj(SplashSheet*,EffectVector*,EffectTexture,unsigned short,float,float);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void set_sheet_obj(SplashSheet*,EffectVector*,float,float,EffectTexture,unsigned short);
#endif
extern void set_fog_sheet_obj(SplashSheet*);
extern int rand(void);
extern EffectTexture SMOKE1_TEX;
extern void ExecSplashFallsSmokeRise(SplashSheet*);
#endif
