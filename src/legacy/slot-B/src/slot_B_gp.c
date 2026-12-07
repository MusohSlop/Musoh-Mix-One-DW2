typedef unsigned long long u64;
extern volatile int gbDrawFlag;
extern volatile int gbMainRun;
extern volatile u64 gClearColor;
extern void (*gUserCallBack)(void);
extern int gMaxDispCnt;
extern unsigned char *pGobjHeap;
extern unsigned char *pFobjHeap;
extern unsigned char *pLineHeap;
extern unsigned char *pUlHeap;
extern unsigned char *pCobjHeap;
extern unsigned int g_ui32Repeat1st;
extern unsigned int g_ui32Repeat2nd;

void SetDraw(int draw) { gbDrawFlag = draw; }
void SetSwap(int swap) { gbMainRun = swap ^ 1; }
u64 StoreClearColor(void) { return gClearColor; }
void LoadClearColor(u64 color) { gClearColor = color; }
void set_user_callback(void (*callback)(void)) { gUserCallBack = callback; }
void reset_user_callback(void) { gUserCallBack = 0; }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "disp_slots.h"     /* PC: up to the battle's own number of slots (EVERY UNIT DRAWN) */
void SetMaxDispCnt(int count)
{
    if (count < 0) count = 0;
    gMaxDispCnt = count < DISP_UNITS + 1 ? count : DISP_UNITS;
}
#else
void SetMaxDispCnt(int count)
{
    if (count < 0) count = 0;
    gMaxDispCnt = count < 29 ? count : 28;
}
#endif
void *GetGobjHeap(int size) { pGobjHeap += size; return pGobjHeap - size; }
void *GetFobjHeap(int size) { pFobjHeap += size; return pFobjHeap - size; }
void *GetLineHeap(int size) { pLineHeap += size; return pLineHeap - size; }
void *GetUlHeap(int size) { pUlHeap += size; return pUlHeap - size; }
void *GetCobjHeap(int size) { pCobjHeap += size; return pCobjHeap - size; }
void GetPadRepeatVCount(unsigned int *first, unsigned int *second)
{
    *first = g_ui32Repeat1st;
    *second = g_ui32Repeat2nd;
}
