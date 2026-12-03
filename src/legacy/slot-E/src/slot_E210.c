#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned long long u64;
typedef struct {char pad[3552],back[2][112],font[464];float direction[4],position[4],camera[4],target[4];} Clear3;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[32]; void *dw2_p20; void *dw2_p24; void *dw2_p28; void *dw2_p2c; void *dw2_p30; void *dw2_p34; void *dw2_p38; char dw2_pad_3c[4];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float direction[4],position[4];} Frame;
#else
typedef struct {char pad[64];float direction[4],position[4];} Frame;
#endif
typedef struct {char pad[80];Frame frame;} Unit;
extern Clear3 *cl3buf;
extern Unit *stgclear_unit;
extern volatile u64 pad_data;
extern int gGameMode;
extern void run_frame0(Frame*),SetCameraPos(float*),SetCameraInt(float*),SetView(void),make_stage_clip_matrix(void),SetLight(void),calc_unit_matrix(void),disp_unit(void),g_set_briefing_back(void*);
void stgclear3_set(void) {
 Frame *frame=&stgclear_unit->frame;
 float *direction=cl3buf->direction,*position=cl3buf->position,*camera=cl3buf->camera,*target=cl3buf->target;
 int mode=gGameMode;
 gGameMode=4;
 run_frame0(frame);
 if(pad_data&0x400) {
  direction[1]+=0.03490658477f;
  if(direction[1]>=3.141592741f)direction[1]-=6.283185482f;
 } else if(pad_data&0x800) {
  direction[1]-=0.03490658477f;
  if(direction[1]<=-3.141592741f)direction[1]+=6.283185482f;
 }
 frame->direction[0]=direction[0]; frame->direction[1]=direction[1]; frame->direction[2]=direction[2]; frame->direction[3]=direction[3]; frame->position[0]=position[0]; frame->position[1]=position[1]; frame->position[2]=position[2]; frame->position[3]=position[3];
 SetCameraPos(camera);SetCameraInt(target);SetView();make_stage_clip_matrix();SetLight();calc_unit_matrix();disp_unit();
 gGameMode=mode;g_set_briefing_back(cl3buf->back[DW2_FRAME_PARITY]);
}
