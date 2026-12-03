#include "frame_parity.h"
#include "054_charsel.h"
#define SCE_GS_SET_RGBAQ(r,g,b,a,q) ((u64)(r)|((u64)(g)<<8)|((u64)(b)<<16)|((u64)(a)<<24)|((u64)(q)<<32))
typedef unsigned long long u64;
typedef struct {u64 data[10];} Cursor122;
typedef struct {char header[0xc20];Cursor122 cursor[4];} Frame122;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the unit's motion frame (021_frame.h's Frame; 054_charsel.h's CselModel) */
typedef struct {char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float frame,end;char rest[0x18];void *dw2_p20[7];char dw2_r3c[4];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_r40[128]; void *dw2_pc0[3]; char dw2_dw2_r40_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_r40_d0[220];void *dw2_p1ac;char dw2_r1b0[0x1cc-0x1b0];void *dw2_p1cc;char dw2_r1d0[0x200-0x1d0];} Motion122;
#else
typedef struct {float frame,end;char rest[0x1f8];} Motion122;
#endif
typedef struct {char header[0x26];unsigned char action;char gap[0x29];Motion122 motion;} Model122;
typedef struct {char header[CSEL_PKT_OFS];Frame122 frames[2];char gap[0x190];Model122 models[28];char gap2[0x10];int phase;char gap3[0x10];int selected;char gap4[0xc];int voice,ticks;} Select122;
extern Select122 *csel_buff;
extern int menuLoadVoice,play_side_select;
extern unsigned char g_csel_char_table[28][2];
extern void msVoiceOn(int,int,int,int,int);extern int msGetChStat(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_motion(float,int,Motion122*),set_next_motion(int,Motion122*,float),run_frame0(Motion122*),set_ps_cursor(Cursor122*,int),calc_unit_matrix(void),SetView(void),SetLight(void);
#define set_next_motion(f, m, w) (set_next_motion)(m, w, f)   /* the definition takes the float last */
#else
extern void set_motion(float,int,Motion122*),set_next_motion(float,int,Motion122*),run_frame0(Motion122*),set_ps_cursor(Cursor122*,int),calc_unit_matrix(void),SetView(void),SetLight(void);
#endif
int set_end_charsel(void)
{
 int stopped=0,i;Model122 *model=&csel_buff->models[csel_buff->selected];Motion122 *motion=&model->motion;
 if(++csel_buff->phase==1){
  csel_buff->voice=menuLoadVoice;msVoiceOn(3,g_csel_char_table[csel_buff->selected][0],0,127,64);
  set_motion(0.0f,model->action*3+1,motion);set_next_motion(motion->end,model->action*3+2,motion);
 }
 model=csel_buff->models;
 for(i=0;i<28;i++,model++){
  motion=&model->motion;
  if(i!=csel_buff->selected)run_frame0(motion);else if(!stopped)run_frame0(motion);
 }
 if(play_side_select){
  for(i=2;i<6;i++){
   Cursor122 *p=&csel_buff->frames[DW2_FRAME_PARITY].cursor[i-2];int value;u64 color;
   set_ps_cursor(p,i);value=(csel_buff->ticks*32)%448;if(value<224)value+=8;else value=455-value;
   color=SCE_GS_SET_RGBAQ(value,value,value,0x80,1);
   p->data[1]=p->data[3]=p->data[5]=p->data[7]=color;
  }
 }
 calc_unit_matrix();SetView();SetLight();
 if(csel_buff->phase<2)return 0;
 if(msGetChStat(3))return 0;
 csel_buff->phase=0;return 1;
}
