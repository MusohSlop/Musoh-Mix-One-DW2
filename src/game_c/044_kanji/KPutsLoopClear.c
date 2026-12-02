#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_LOOP 0x48e24
#define KC_FADES 0x52a7c
#else
#define KC_LOOP 0x27224
#define KC_FADES 0x2cafc
#endif
typedef union PrintCursor {unsigned int packed;struct {unsigned short object,seat;} index;} PrintCursor;
typedef struct SeatEntry {int active,pad,index,tail;} SeatEntry;
typedef struct FadeState {int active,direction,start,end,clear;int pad[3];int time,counter;} FadeState;
typedef struct LoopPrintState {unsigned char pad[KC_LOOP];PrintCursor cursor;SeatEntry seats[4];unsigned char pad3[KC_FADES-(KC_LOOP+0x44)];FadeState fades[4];} LoopPrintState;
extern LoopPrintState kc;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void KPutsPlconClear(unsigned int);   /* as defined */
#define KPutsPlconClear(i) (KPutsPlconClear)((unsigned short)(i))   /* the caller passes a halfword */
#else
extern void KPutsPlconClear(unsigned short);
#endif
static inline void set_fade(FadeState*p,int direction,int time,int clear){p->active=1;p->direction=direction;p->start=direction?48:0;p->end=direction?0:48;p->clear=clear;p->time=time;p->counter=0;}
unsigned int KPutsLoopClear(void){unsigned int seat;KPutsPlconClear(kc.cursor.index.object);seat=kc.cursor.index.seat;if(seat<4&&kc.seats[seat].active){FadeState*p=&kc.fades[seat];set_fade(p,1,12,1);}return kc.cursor.packed=0x40080;}
#else
typedef union PrintCursor {unsigned int packed;struct {unsigned short object,seat;} index;} PrintCursor;
typedef struct SeatEntry {int active,pad,index,tail;} SeatEntry;
typedef struct FadeState {int active,direction,start,end,clear;int pad[3];int time,counter;} FadeState;
typedef struct LoopPrintState {unsigned char pad[0x12e38];PrintCursor cursor;unsigned int pad2;SeatEntry seats[4];unsigned char pad3[0x47a4];FadeState fades[4];} LoopPrintState;
extern LoopPrintState kc;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void KPutsPlconClear(unsigned int);   /* as defined */
#define KPutsPlconClear(i) (KPutsPlconClear)((unsigned short)(i))   /* the caller passes a halfword */
#else
extern void KPutsPlconClear(unsigned short);
#endif
static inline void set_fade(FadeState*p,int direction,int time,int clear){p->active=1;p->direction=direction;p->start=direction?48:0;p->end=direction?0:48;p->clear=clear;p->time=time;p->counter=0;}
unsigned int KPutsLoopClear(void){unsigned int seat;KPutsPlconClear(kc.cursor.index.object);seat=kc.cursor.index.seat;if(seat<4&&kc.seats[seat].active){FadeState*p=&kc.fades[seat];set_fade(p,1,12,1);}return kc.cursor.packed=0x40100;}
#endif
