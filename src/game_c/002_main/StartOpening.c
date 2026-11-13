typedef struct {unsigned char status,second,minute,hour,pad[4];} Clock;
typedef struct {char data[224];} Opening __attribute__((aligned(16)));
typedef struct {char data[96];} ImageLoad __attribute__((aligned(16)));
extern struct {char pad[5600];int x,y;} gstatus;
extern volatile int gResH;
extern int sceCdReadClock(Clock*),RunOpening(Opening*,int,int),wait_vsync(void);
extern void srand(unsigned),MakeOpeningInfo(Opening*,int,int),stop_main_callback(void),SetGraphicModeDefault(void),SetDisplayPosition(int,int),set_main_callback(void),FlushCache(int),free(void*),SetClearColor(int,int,int),SetCrtOnOff(int,int,int,int),kSndWrapBGMstop(void),kSndWrapFlush(int),init_main_reload(int);
extern void*memalign(unsigned,unsigned),*memset(void*,int,unsigned);

extern int sceGsSetDefLoadImage(ImageLoad*,short,short,short,short,short,short,short);

extern int sceGsExecLoadImage(ImageLoad*,void*);

extern int sceGsSyncPath(int,int);

static inline void ClearLine(ImageLoad*load,short row){void*p;sceGsSetDefLoadImage(load,0,gResH/64,2,0,row,640,1);p=memalign(16,1280);memset(p,255,1280);FlushCache(0);sceGsExecLoadImage(load,p);sceGsSyncPath(0,0);free(p);}
int StartOpening(int mode,int arg){Clock clock;Opening info;ImageLoad load;int result;if(mode){sceCdReadClock(&clock);srand(clock.hour+clock.minute+clock.second);}MakeOpeningInfo(&info,mode,arg);result=RunOpening(&info,gstatus.x,gstatus.y);stop_main_callback();SetGraphicModeDefault();SetDisplayPosition(gstatus.x,gstatus.y);set_main_callback();if(mode){if(!result){int i;for(i=0;i<480;i++){ClearLine(&load,i);}}{int color=result?0:255;SetClearColor(color,color,color);}}else SetCrtOnOff(0,0,0,0);wait_vsync();wait_vsync();kSndWrapBGMstop();kSndWrapFlush(1);init_main_reload(2);if(!mode)SetCrtOnOff(1,0,0,0);return result;}
