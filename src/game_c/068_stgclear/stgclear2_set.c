#include "frame_parity.h"
#include "068_stgclear.h"
/* Europe: the stage-clear work areas (cl1buf, cl2buf, cl3buf) have a 256-byte text buffer
 * (64 in Japan and the US), so every member after it is 192 bytes further on. */
#if DW2_REGION >= DW2_REGION_EU
#define STG_TEXT_N 256
#else
#define STG_TEXT_N 64
#endif
/* Germany: each mode-text buffer is 1728 bytes (1440 elsewhere), so later members move 576 bytes. */
#if DW2_REGION == DW2_REGION_DE
#define STG_MODE_N 1728
#else
#define STG_MODE_N 1440
#endif
#define STG_AFTER_TEXT(o) ((o) + STG_TEXT_N - 64 + 2 * (STG_MODE_N - 1440))
#define STG_AFTER_MODES(o) ((o) + 2 * (STG_MODE_N - 1440))
typedef unsigned long long u64;
struct Gour{u64 q[10];};struct Packet{char vif[16];u64 tag[2];struct Gour gour;char background[160];};
struct Clear1{char modes[2][STG_MODE_N],env[2][144];struct Packet packets[2];char backs[2][112],font[464],model0[16],model1[16],model2[16],model3[16],text[STG_TEXT_N];int count,pages,items[19],unused,values[7],targets[7],text_ids[7],counter;char pad[16];};
extern struct Clear1*cl1buf;extern int maindata[],cl1_data_max[7],cl1_xy[],gResV_div;extern short cl1_mj_xy[14][STG_XY_W];extern const char*cl1_moji[14],*chara_name[];extern u64 GR_TAG[2];
extern void*memalign(unsigned,unsigned);extern void FlushCache(int),setup_View(void),stgclear_model_init(void*,void*,void*,void*),g_IntMinMaxClip(int*,int,int),g_init_font_moji(void*),g_set_DefMenuEnv(void*),g_make_mode_moji_vifgt(void*),g_set_vifcode4(void*,int),g_init_briefing_stagename_back(void*),init_gour(void*,int),g_ivector_SetInitData(int*,int*,int),g_ivector_ADD_gScreen(int*),g_ivector_SLL_4(int*),g_set_GourXYZ(void*,int*,unsigned),g_init_briefing_back(void*),g_set_briefing_stagename(void*),g_strcpy2(char*,const char*),g_kWindowCol(int,int);
extern int g_set_font_moji3(void*,const char*,const short*,int),g_kPutNum3(void*,const char*,const short*,int),g_set_font_moji(void*,const char*,int,int,int,int,int);
struct Sprite64{char data[64];};struct Packet2{struct Packet base;u64 tag[2];struct Sprite64 sprites[18];};
struct Clear2{char modes[2][STG_MODE_N],env[2][144];struct Packet2 packets[2];char backs[2][112],font[464],model0[16],model1[16],model2[16],model3[16],text[STG_TEXT_N];int values[2],total,unused1,text_ids[2],name_id,button,unused2[4],stats[6],counter,unused3,field,goei[2],unused4;};
extern struct Clear2*cl2buf;extern int cl2_data_max;extern u64 SPTEX_TAG[2];extern short bf_s_xy[18][9],cl2_mj_xy[13][STG_XY_W],cl2_g_xy[];extern const char*cl2_moji[9];
extern int set_general_name_id(int);extern void g_init_SpriTex(void*,int),g_set_SprtXYZ(void*,int*,unsigned),g_set_SprtUV(void*,int*);extern int stgclear2_set_bu_kai(void);extern int stgclear2_set_go_param(int),stgclear2_set_goei(int);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[32]; void *dw2_p20; void *dw2_p24; void *dw2_p28; void *dw2_p2c; void *dw2_p30; void *dw2_p34; void *dw2_p38; char dw2_pad_3c[4];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float direction[4],position[4];} Frame;
#else
typedef struct {char pad[64];float direction[4],position[4];} Frame;
#endif
typedef struct {char pad[80];Frame frame;} Unit;
extern Unit *stgclear_unit;extern int gGameMode;
extern void run_frame0(Frame*),SetCameraPos(float*),SetCameraInt(float*),SetView(void),make_stage_clip_matrix(void),SetLight(void),calc_unit_matrix(void),disp_unit(void),g_set_briefing_back(void*),stgclear2_set_gauge(int),g_clear_font_moji(void*,int);
extern void msSeOnMenu(unsigned int,unsigned char);
static inline int approach(int *value,int target,int step) {
 int next,more;
 if(target<*value){next=*value-step;more=target<next;}
 else {next=*value+step;more=next<target;}
 *value=next;return more;
}
static inline void refresh_result(void) {
   if(set_general_name_id(cl2buf->values[0]) && stgclear2_set_bu_kai())msSeOnMenu(10,127);
   g_strcpy2(cl2buf->text,cl2_moji[7]);g_clear_font_moji(cl2buf->font,cl2buf->text_ids[0]);
   cl2buf->text_ids[0]=g_kPutNum3(cl2buf->font,cl2buf->text,cl2_mj_xy[7],cl2buf->values[0]);
   if(stgclear2_set_goei(0)) {
    g_strcpy2(cl2buf->text,cl2_moji[8]);g_clear_font_moji(cl2buf->font,cl2buf->text_ids[1]);
    cl2buf->text_ids[1]=g_kPutNum3(cl2buf->font,cl2buf->text,cl2_mj_xy[8],cl2buf->values[1]);
   }
}
void stgclear2_set(int active) {
 Frame *frame=&stgclear_unit->frame;
 float *direction=(float*)cl2buf->model0,*position=(float*)cl2buf->model1,*camera=(float*)cl2buf->model2,*target=(float*)cl2buf->model3;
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

 gGameMode=mode;
 if(active) {
  switch(cl2buf->counter) {
  case 0:cl2buf->unused3=6;cl2buf->counter++;break;
  case 1:if(--cl2buf->unused3==0)cl2buf->counter++;break;
  case 2:
   {int current=cl2buf->values[0],target=cl2buf->total,next,more;
    if(current<=target){next=current+31;more=next<target;}
    else {next=current-31;more=target<next;}
    cl2buf->values[0]=next;
    if(!more){cl2buf->values[0]=target;cl2buf->counter++;}
   }
  refresh:
   refresh_result();
   break;
  case 3:case 11:cl2buf->counter=-1;break;
  case 10:cl2buf->values[0]=cl2buf->total;cl2buf->counter++;goto refresh;
  }
  stgclear2_set_gauge((DW2_FRAME_PARITY));
  g_set_briefing_back(cl2buf->backs[(DW2_FRAME_PARITY)]);
 }
}
