#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
extern volatile unsigned long long pad_data;
extern char gVif1Packet[2][32];
extern int NowBgmVolumGet(void),fade_proc(void*,int),wait_vsync(void),kSndWrapFlush(int),kSndWrapBGMvolume(int);
extern void fade_start(int,int,int),set_List_control(int),draw_List_control(int),set_charsel(void),calc_unit_matrix(void),SetView(void),SetLight(void),disp_unit(void),draw_charsel(void),KPutsVifTrans(void),g_IntMinMaxClip(int*,int,int);
static __inline__ int ResetPressed(void){return pad_data&1;}
int charsel_fade_loop(int mode,int keep_music)
{
 int *frame=(int*)DW2_FRAME_PARITY_ADDR;
 int duration=30;int result=0,volume=NowBgmVolumGet(),step=-volume,done,value;
 fade_start(duration,0,mode);volume*=duration;
 do {
  set_List_control(*frame);if(!mode)set_charsel();calc_unit_matrix();SetView();SetLight();disp_unit();draw_charsel();draw_List_control(*frame);KPutsVifTrans();kSndWrapFlush(1);
  {int active=*frame;done=fade_proc(gVif1Packet[active],active);}
  if(mode&&keep_music!=1){value=volume/duration;g_IntMinMaxClip(&value,0,8191);kSndWrapBGMvolume(value);}
  wait_vsync();if(pad_data&8)if(ResetPressed()){result=2;break;}
  volume+=step;
 }while(!done);
 return result;
}
