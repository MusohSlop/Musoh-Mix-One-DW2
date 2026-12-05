#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define ENDING_MOJI_Y 346 /* EU: credit lines start higher on the PAL screen */
#else
#define ENDING_MOJI_Y 364
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: on x86-64 the work area as include/053_ending.h's EndingWork lays it out there: the eight still pointers take
   32 bytes more (the text pointers at 0xcc8, JP 0xcd8), the two text pointers 8 more (the line at 0x247c, JP
   0xeb8); 9416 bytes (JP 3856), 9376 (3808) on 32 bits */
#if DW2_REGION >= DW2_REGION_US
typedef struct {unsigned char pad[2624];int lines[50];unsigned char pad2[__SIZEOF_POINTER__ == 8 ? 448 : 416];void *text,*cursor;unsigned char pad3[0x17a4];int line;unsigned char tail[0x48];} Ending;
typedef char check_ending_size[sizeof(Ending) == (__SIZEOF_POINTER__ == 8 ? 9416 : 9376) ? 1 : -1];
#else
typedef struct {unsigned char pad[2624];int lines[51];unsigned char pad2[__SIZEOF_POINTER__ == 8 ? 460 : 420];void *text,*cursor;unsigned char pad3[464];int line,page;unsigned char tail[80];} Ending;
typedef char check_ending_size[sizeof(Ending) == (__SIZEOF_POINTER__ == 8 ? 3856 : 3808) ? 1 : -1];
#endif
#else
#if DW2_REGION >= DW2_REGION_US
/* US: 50 line handles ("none" 128), a 0x17a8-byte message buffer, the work area 0x24a0 bytes. */
typedef struct {unsigned char pad[2624];int lines[50];unsigned char pad2[416];void *text,*cursor;unsigned char pad3[0x17a4];int line;unsigned char tail[0x48];} Ending;
#else
typedef struct {unsigned char pad[2624];int lines[51];unsigned char pad2[420];void *text,*cursor;unsigned char pad3[464];int line,page;unsigned char tail[80];} Ending;
#endif
#endif
extern Ending *ecp;
extern void *memalign(unsigned int,unsigned int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *,int,__SIZE_TYPE__);
#else
extern void *memset(void *,int,unsigned int);
#endif
extern void ending_arg_init(void);
extern void KPutsClear(void),KPutsSeatClearFast(void),KPutsStandard(void),EndingPreMsgMake(void),still_load(void);
extern void KPutsHdSet(int),KPutsStbSet(int,int),KPutsTbmaxSet(int);
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int,int);
#else
extern void KWindowMojiSize(int);
#endif
extern void KWindowSize(int,int),KWindowPos(int,int),KWindowSetRetwy(int),KWindowMCol(int),KWindowPutType(int);
extern void KPutsInitSub(void *,int);
extern void set_movie_abortfunc(void *),set_movie_appfunc(void (*)(void));
extern void movie_endingfunc(void);
void EnidingInit(void) {
    unsigned int i;
#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    ecp=memalign(16,sizeof(Ending));
    memset(ecp,0,sizeof(Ending));
#else
    ecp=memalign(16,9376);
    memset(ecp,0,9376);
#endif
    for(i=0;i<50;++i)ecp->lines[i]=128;
    ecp->line=0;
    ending_arg_init();
    ecp->text=memalign(16,6051);
    memset(ecp->text,0,6050);
    ecp->cursor=ecp->text;
    KPutsClear();KPutsSeatClearFast();KPutsHdSet(7);KPutsStandard();
    KWindowSize(520,20);KWindowPos(24,ENDING_MOJI_Y);KWindowMojiSize(16,20);KWindowSetRetwy(20);KWindowMCol(15);
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    ecp=memalign(16,sizeof(Ending));
    memset(ecp,0,sizeof(Ending));
#else
    ecp=memalign(16,3808);
    memset(ecp,0,3808);
#endif
    for(i=0;i<51;++i)ecp->lines[i]=256;
    ecp->line=0;ecp->page=0;
    ending_arg_init();
    ecp->text=memalign(16,2143);
    memset(ecp->text,0,1071);
    ecp->cursor=ecp->text;
    KPutsClear();KPutsSeatClearFast();KPutsHdSet(7);KPutsStbSet(1,0);KPutsTbmaxSet(1764);KPutsStandard();
    KWindowSize(480,28);KWindowPos(24,416);KWindowMojiSize(24);KWindowSetRetwy(28);KWindowMCol(15);KWindowPutType(2);
#endif
    EndingPreMsgMake();still_load();
    KPutsInitSub(ecp,6);KPutsInitSub((unsigned char *)ecp+160,6);
    set_movie_abortfunc(0);set_movie_appfunc(movie_endingfunc);
}
