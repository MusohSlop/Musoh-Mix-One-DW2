typedef unsigned char u8;
extern int movie_mainkeyfunc(void);
extern void set_movie_abortfunc(int (*)(void)),set_movie_appfunc(void *);
extern u8 *gpDBuffPtr;
extern int fade_data[];
extern void fade_set_alpha(void);
extern u8 gPlayerData[];
extern void msSeOnId(int,int,int,int,int,int),run_frame0(void);
typedef struct {u8 prefix[32];int active,time;u8 tail[8];} LocalLight;
extern LocalLight gLocalLight[];
void iMovieSkipSet(int enable){set_movie_abortfunc(enable?movie_mainkeyfunc:0);set_movie_appfunc(0);}
void RenewLocalLight(void){LocalLight*p=gLocalLight;int i;for(i=0;i>=0;i--,p++){if(p->active>0){if(--p->time==0){p->active=0;p->time=0;}}}}
int fade_proc(void){int done;if(fade_data[0]){fade_data[0]--;done=0;}else done=1;fade_set_alpha();return done;}
void ExitBriefingPlayer(void){void*p=*(void**)(gPlayerData+36);unsigned int motion=*(unsigned short*)((u8*)p+60);if(motion-123<2)msSeOnId(0,30,80,64,60,1);}
void run_frame(void){run_frame0();}
