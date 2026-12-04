typedef struct {unsigned char pad[2624];int lines[51];unsigned char pad2[420];void *text,*cursor;unsigned char pad3[464];int line,page;unsigned char tail[80];} Ending;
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
extern void KWindowSize(int,int),KWindowPos(int,int),KWindowMojiSize(int),KWindowSetRetwy(int),KWindowMCol(int),KWindowPutType(int);
extern void KPutsInitSub(void *,int);
extern void set_movie_abortfunc(void *),set_movie_appfunc(void (*)(void));
extern void movie_endingfunc(void);
void EnidingInit(void) {
    unsigned int i;
    ecp=memalign(16,3808);
    memset(ecp,0,3808);
    for(i=0;i<51;++i)ecp->lines[i]=256;
    ecp->line=0;ecp->page=0;
    ending_arg_init();
    ecp->text=memalign(16,2143);
    memset(ecp->text,0,1071);
    ecp->cursor=ecp->text;
    KPutsClear();KPutsSeatClearFast();KPutsHdSet(7);KPutsStbSet(1,0);KPutsTbmaxSet(1764);KPutsStandard();
    KWindowSize(480,28);KWindowPos(24,416);KWindowMojiSize(24);KWindowSetRetwy(28);KWindowMCol(15);KWindowPutType(2);
    EndingPreMsgMake();still_load();
    KPutsInitSub(ecp,6);KPutsInitSub((unsigned char *)ecp+160,6);
    set_movie_abortfunc(0);set_movie_appfunc(movie_endingfunc);
}
