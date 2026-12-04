typedef unsigned char u8;
extern int movie_mainkeyfunc(void);
extern void set_movie_abortfunc(int (*)(void)),set_movie_appfunc(void *);
extern u8 *gpDBuffPtr;
extern int fade_data[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void fade_set_alpha(void *,int);   /* as defined */
#else
extern void fade_set_alpha(void);
#endif
extern u8 gPlayerData[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void msSeOnId(int,int,int,int,int,int),run_frame0(void *);   /* as defined */
#else
extern void msSeOnId(int,int,int,int,int,int),run_frame0(void);
#endif
typedef struct {u8 prefix[32];int active,time;u8 tail[8];} LocalLight;
extern LocalLight gLocalLight[];
void iMovieSkipSet(int enable){set_movie_abortfunc(enable?movie_mainkeyfunc:0);set_movie_appfunc(0);}
void RenewLocalLight(void){LocalLight*p=gLocalLight;int i;for(i=0;i>=0;i--,p++){if(p->active>0){if(--p->time==0){p->active=0;p->time=0;}}}}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
int fade_proc(void *pk,int id){int done;if(fade_data[0]){fade_data[0]--;done=0;}else done=1;fade_set_alpha(pk,id);return done;}   /* PC: the packet and id its caller passes, which fade_set_alpha reads (the EE left them in $a0, $a1) */
#else
int fade_proc(void){int done;if(fade_data[0]){fade_data[0]--;done=0;}else done=1;fade_set_alpha();return done;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): gPlayerData's frame pointer at 0x28, the frame's motion at 0x58 (021_frame.h Frame) */
void ExitBriefingPlayer(void){void*p=*(void**)(gPlayerData+(__SIZEOF_POINTER__ == 8 ? 40 : 36));unsigned int motion=*(unsigned short*)((u8*)p+(__SIZEOF_POINTER__ == 8 ? 0x58 : 60));if(motion-123<2)msSeOnId(0,30,80,64,60,1);}
#else
void ExitBriefingPlayer(void){void*p=*(void**)(gPlayerData+36);unsigned int motion=*(unsigned short*)((u8*)p+60);if(motion-123<2)msSeOnId(0,30,80,64,60,1);}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void run_frame(void *p){run_frame0(p);}   /* PC: the pointer its caller passes, which run_frame0 reads (the EE left it in $a0) */
#else
void run_frame(void){run_frame0();}
#endif
