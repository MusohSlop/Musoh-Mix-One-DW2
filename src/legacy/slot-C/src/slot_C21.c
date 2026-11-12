typedef struct {
    unsigned char prefix[0x10];
    unsigned short active,phase;
    unsigned char gap[0x48];
    void *first,*second;
    void (*run)(void*);
} EvScheduler;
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
