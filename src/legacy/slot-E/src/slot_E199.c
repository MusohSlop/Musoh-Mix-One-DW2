#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned long long u64;
typedef struct {char data[32];} VifPacket;
typedef struct {char pad[26140];int ticks;char pad2[1088];int target,start,current;} Briefing;
extern Briefing *brbuf;
extern VifPacket gVif1Packet[2];
extern volatile u64 pad_data;
extern void fade_start(int,int,int),set_menu_VS(int),g_all_clear_font_moji(void*),set_menu_item_moji(void),Bri_set(void),Bri_draw(int),KPutsVifTrans(void);
extern int wait_vsync(void);
extern int kSndWrapFlush(int),kSndWrapBGMvolume(int),fade_proc(void*,int);
static inline void clamp_volume(Briefing *b,int minimum,int maximum) {
 if(maximum<b->current)b->current=maximum;
 if(b->current<minimum)b->current=minimum;
}
static inline int reset_pressed(void){return pad_data&1;}
int Bri_fade_loop(int out) {
 int count=0,result=0,menu=2,done;
 fade_start(20,0,out);
 do {
  int frame;
  u64 keys;
  if(menu && --menu==0 && !out) {
   set_menu_VS(0);g_all_clear_font_moji((char*)brbuf+16064);set_menu_item_moji();set_menu_VS(1);
  }
  Bri_set();Bri_draw(1);KPutsVifTrans();kSndWrapFlush(1);
  frame=DW2_FRAME_PARITY;
  done=fade_proc(&gVif1Packet[frame],frame);
  if(out) {
   brbuf->current=brbuf->start+(brbuf->target-brbuf->start)*count/20;
   clamp_volume(brbuf,0,8191);
   kSndWrapBGMvolume(brbuf->current);
  }
  wait_vsync();
  keys=pad_data;
  if((keys&8)&&reset_pressed()){result=3;break;}
  if(done!=1){count++;brbuf->ticks++;}
 } while(done!=1);
 return result;
}
