#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned long long u64;
typedef struct {unsigned char data[32];} VifPacket;
extern VifPacket gVif1Packet[2];
extern volatile u64 pad_data;
extern unsigned char *ssel_buff;
extern void *ss_explain;
extern void fade_start(int,int,int),set_stagesel(void),draw_stagesel(void),KPutsVifTrans(void);
extern void kSndWrapFlush(int);
extern int wait_vsync(void);
extern int fade_proc(void *,int),pad_stagesel(void);
extern int g_kPutsLoop(void *);
extern void g_kPutsLoopClear(void),g_all_clear_font_moji(void *);
static inline int reset_pressed(void) {return pad_data&1;}
static inline int stage_fade(int out) {
    int result,done;
    fade_start(30,0,out);
    result=0;
    do {
        int frame;
        set_stagesel();draw_stagesel();KPutsVifTrans();kSndWrapFlush(1);
        frame=DW2_FRAME_PARITY;
        done=fade_proc(&gVif1Packet[frame],frame);
        wait_vsync();
        if((pad_data&8) && reset_pressed()) {result=2;break;}
    } while(!done);
    return result;
}
int stagesel_main_loop(void) {
    int result=stage_fade(0);
    if(!result) {
        g_kPutsLoop(ss_explain);
        do {
            set_stagesel();draw_stagesel();KPutsVifTrans();kSndWrapFlush(1);wait_vsync();
            result=pad_stagesel();
        } while(result==3);
        g_kPutsLoopClear();
        if(result!=2)result=stage_fade(1);
    }
    g_all_clear_font_moji(ssel_buff+11488);
    wait_vsync();wait_vsync();
    return result;
}
