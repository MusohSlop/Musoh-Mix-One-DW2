#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#if DW2_REGION >= DW2_REGION_EU
#define DW2_CLEAR_H 512
#else
#define DW2_CLEAR_H 480
#endif
typedef struct {unsigned char status,second,minute,hour,pad[4];} Clock;
typedef struct {char data[224];} Opening __attribute__((aligned(16)));
typedef struct {char data[96];} ImageLoad __attribute__((aligned(16)));
extern struct {char pad[5600];int x,y;} gstatus;
extern volatile int gResH;
extern int sceCdReadClock(Clock*),RunOpening(Opening*,int,int),wait_vsync(void);
extern void srand(unsigned),MakeOpeningInfo(Opening*,int,int),stop_main_callback(void),SetGraphicModeDefault(void),SetDisplayPosition(int,int),set_main_callback(void),FlushCache(int),free(void*),SetClearColor(int,int,int),SetCrtOnOff(int,int,int,int),kSndWrapFlush(int),init_main_reload(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memalign(unsigned,unsigned),*memset(void*,int,__SIZE_TYPE__);
#else
extern void*memalign(unsigned,unsigned),*memset(void*,int,unsigned);
#endif

extern int sceGsSetDefLoadImage(ImageLoad*,short,short,short,short,short,short,short);

extern int sceGsExecLoadImage(ImageLoad*,void*);

extern int sceGsSyncPath(int,unsigned short);
extern int kSndWrapBGMstop(void);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static inline void ClearLine(short y){ImageLoad load;void *p;r_image_load_init(&load,0,gResH/64,2,0,y,640,1);p=memalign(16,1280);memset(p,255,1280);r_image_load(&load,p);r_sync(0);free(p);}
#else
static inline void ClearLine(short y){ImageLoad load;void *p;sceGsSetDefLoadImage(&load,0,gResH/64,2,0,y,640,1);p=memalign(16,1280);memset(p,255,1280);FlushCache(0);sceGsExecLoadImage(&load,p);sceGsSyncPath(0,0);free(p);}
#endif
static inline void ClearLines(int top,int n){int i;for(i=0;i<n;i++)ClearLine(top+i);}
int StartOpening(int mode,int arg){Clock clock;Opening info;int result;if(mode){sceCdReadClock(&clock);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 {extern char*getenv(const char*);if(getenv("DW2_LOCKSTEP"))clock.hour=clock.minute=clock.second=0;}  /* PC, lockstep: the opening's stage, time and weather not from the time of day */
#endif
 srand(clock.hour+clock.minute+clock.second);}MakeOpeningInfo(&info,mode,arg);result=RunOpening(&info,gstatus.x,gstatus.y);stop_main_callback();SetGraphicModeDefault();SetDisplayPosition(gstatus.x,gstatus.y);set_main_callback();if(mode){if(!result){ClearLines(0,DW2_CLEAR_H);}{int color=result?0:255;SetClearColor(color,color,color);}}else SetCrtOnOff(0,0,0,0);wait_vsync();wait_vsync();kSndWrapBGMstop();kSndWrapFlush(1);init_main_reload(2);if(!mode)SetCrtOnOff(1,0,0,0);return result;}
