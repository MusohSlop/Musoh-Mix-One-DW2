#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a cont-list object (include/dw2_listobj.h): its list node's pointers named, its data 16-aligned at
   0x20, first/second/run at 0x70/0x78/0x80 on x86-64 */
typedef struct {
    unsigned char prefix[0x8];
    void *dw2_next,*dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned short active,phase;
    unsigned char gap[0x48];
    void *first,*second;
    void (*run)(void*);
} EvScheduler;
#else
typedef struct {
    unsigned char prefix[0x10];
    unsigned short active,phase;
    unsigned char gap[0x48];
    void *first,*second;
    void (*run)(void*);
} EvScheduler;
#endif
typedef struct { unsigned char prefix[0x14];int a,b,c; } EventData;
extern int g_EventStartData(EventData*);
extern EvScheduler *getList(int);
extern void *g_GetEventDataPtr(int,int,int,int);
extern void g_EventSearchTypeFade(int,void*);
extern int g_EventGetFadeType(void);
extern void g_EventSetFadeFlag(int);
extern void fade_start(int,int,int);
extern void kanji_fade(int);
extern void _SetEvScheduler(void*);
extern int gGameMode,gGameModeSet;
void g_InitEvScheduler(EventData *data,int mode)
{
    EvScheduler *p;
    if (g_EventStartData(data)) {
        p=getList(6);
        if (p) {
            p->phase=0;
            p->active=1;
            p->first=g_GetEventDataPtr(data->c,0,data->a,data->b);
            p->second=g_GetEventDataPtr(data->c,1,data->a,data->b);
            g_EventSearchTypeFade(17,p->first);
            if (mode==16) {
                gGameModeSet |= 16;
                fade_start(40,g_EventGetFadeType(),1);
                kanji_fade(1);
                g_EventSetFadeFlag(1);
            } else gGameMode |= 2;
            p->run=_SetEvScheduler;
        }
    }
}
void g_ExecEvScheduler(EventData *data,int mode)
{
    EvScheduler *p=getList(6);
    if (p) {
        p->phase=0;
        p->active=1;
        p->first=g_GetEventDataPtr(data->c,0,data->a,data->b);
        p->second=g_GetEventDataPtr(data->c,1,data->a,data->b);
        g_EventSearchTypeFade(17,p->first);
        if (mode==16) {
            gGameModeSet |= 16;
            fade_start(40,g_EventGetFadeType(),1);
            kanji_fade(1);
            g_EventSetFadeFlag(1);
        } else gGameMode |= 2;
        p->run=_SetEvScheduler;
    }
}
