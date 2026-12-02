#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef struct {char pad[0x7aa4];int selected;char gap[0x14];int side_prompt,army;} Select123;
extern Select123 *csel_buff;
extern struct {char pad[0x2e78];int current;} *ssel_buff;
extern struct {char pad[0x3e91];unsigned char scenario;char gap[2];int stage;} maindata;
extern struct {char pad[0x1e24];int side_unlocked;} gstatus;
extern int play_side_select;
extern unsigned char g_csel_char_table[28][2];
extern char *cs_explain[];
extern volatile unsigned long long pad_data;
extern int charsel_fade_loop(int,int),pad_charsel(void),set_end_charsel(void),wait_vsync(void),kSndWrapFlush(int),get_play_side(int,int),g_kPutsLoop(const char*);
extern void set_pc_pos(void),set_List_control(int),set_charsel(void),calc_unit_matrix(void),SetView(void),SetLight(void),disp_unit(void),draw_charsel(void),draw_List_control(int),KPutsVifTrans(void),g_kPutsLoopClear(void),g_all_clear_font_moji(void*);
static __inline__ int ResetPressed(void){return pad_data&1;}
int charsel_main_loop(void)
{
 int result,done;set_pc_pos();csel_buff->side_prompt=0;result=charsel_fade_loop(0,0);
 restart:
 if(result!=2){
  g_kPutsLoop(cs_explain[0]);
  do {
   set_List_control(DW2_FRAME_PARITY);set_charsel();calc_unit_matrix();SetView();SetLight();disp_unit();draw_charsel();draw_List_control(DW2_FRAME_PARITY);KPutsVifTrans();kSndWrapFlush(1);wait_vsync();result=pad_charsel();
   if(!csel_buff->side_prompt&&!result){
    if(maindata.stage==6&&gstatus.side_unlocked)play_side_select=1;
    if(play_side_select){result=3;g_kPutsLoop(cs_explain[1]);csel_buff->side_prompt=1;}
    {int scenario=maindata.stage==6?ssel_buff->current:maindata.scenario;csel_buff->army=get_play_side(scenario,g_csel_char_table[csel_buff->selected][0]);}
   }
  }while(result==3);
  if(csel_buff->side_prompt&&result==1){csel_buff->side_prompt=0;goto restart;}
  g_kPutsLoopClear();
  if(!result){do{set_List_control(DW2_FRAME_PARITY);done=set_end_charsel();disp_unit();draw_charsel();draw_List_control(DW2_FRAME_PARITY);KPutsVifTrans();kSndWrapFlush(1);wait_vsync();if(pad_data&8)if(ResetPressed()){result=2;break;}}while(!done);}
  if(result!=2){if(result==1){result=charsel_fade_loop(1,1);if(result!=2)result=1;}else result=charsel_fade_loop(1,result);}
 }
 g_all_clear_font_moji((char*)csel_buff+0x3830);wait_vsync();wait_vsync();return result;
}
