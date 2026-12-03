#include "frame_parity.h"
#include "region.h"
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
struct Clear1{char modes[2][STG_MODE_N],env[2][144];struct Packet packets[2];char backs[2][112],font[464],model0[16],model1[16],model2[16],model3[16],text[STG_TEXT_N];int count,pages,items[19],unused,values[7],targets[7],text_ids[7],counter,delay;char pad[12];};
extern struct Clear1*cl1buf;extern int maindata[],cl1_data_max[7],cl1_xy[],gResV_div;
#if DW2_REGION >= DW2_REGION_US
extern short cl1_mj_xy[14][8];
#else
extern short cl1_mj_xy[14][6];
#endif
extern const char*cl1_moji[14],*chara_name[];extern u64 GR_TAG[2];
extern void*memalign(unsigned,unsigned);extern void FlushCache(int),setup_View(void),stgclear_model_init(void*,void*,void*,void*),g_IntMinMaxClip(int*,int,int),g_init_font_moji(void*),g_set_DefMenuEnv(void*),g_make_mode_moji_vifgt(void*),g_set_vifcode4(void*,int),g_init_briefing_stagename_back(void*),init_gour(void*,int),g_ivector_SetInitData(int*,int*,int),g_ivector_ADD_gScreen(int*),g_ivector_SLL_4(int*),g_set_GourXYZ(void*,int*,unsigned),g_init_briefing_back(void*),g_set_briefing_stagename(void*),g_strcpy2(char*,const char*),g_kWindowCol(int,int);
extern int g_set_font_moji3(void*,const char*,const short*,int),g_kPutNum3(void*,const char*,const short*,int),g_set_font_moji(void*,const char*,int,int,int,int,int);
struct Sprite64{char data[64];};struct Packet2{struct Packet base;u64 tag[2];struct Sprite64 sprites[18];};
struct Clear2{char modes[2][STG_MODE_N],env[2][144];struct Packet2 packets[2];char backs[2][112],font[464],model0[16],model1[16],model2[16],model3[16],text[STG_TEXT_N];int values[2],total,unused1,text_ids[2],name_id,button,unused2[4],stats[6],counter,unused3,field,goei[2],unused4;};
extern struct Clear2*cl2buf;extern int cl2_data_max;extern u64 SPTEX_TAG[2];extern short bf_s_xy[18][9],cl2_mj_xy[13][6],cl2_g_xy[];extern const char*cl2_moji[9];
extern int set_general_name_id(int);extern void g_init_SpriTex(void*,int),g_set_SprtXYZ(void*,int*,unsigned),g_set_SprtUV(void*,int*);extern int stgclear2_set_bu_kai(void);extern int stgclear2_set_go_param(int),stgclear2_set_goei(int);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[32]; void *dw2_p20; void *dw2_p24; void *dw2_p28; void *dw2_p2c; void *dw2_p30; void *dw2_p34; void *dw2_p38; char dw2_pad_3c[4];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float direction[4],position[4];} Frame;
#else
typedef struct {char pad[64];float direction[4],position[4];} Frame;
#endif
typedef struct {char pad[80];Frame frame;} Unit;
extern Unit *stgclear_unit;extern int gGameMode;extern volatile u64 pad_data;
extern void run_frame0(Frame*),SetCameraPos(float*),SetCameraInt(float*),SetView(void),make_stage_clip_matrix(void),SetLight(void),calc_unit_matrix(void),disp_unit(void),g_set_briefing_back(void*),stgclear2_set_gauge(int),g_clear_font_moji(void*,int);
extern int msSeOnMenu(int,int);
static inline void animate_value(int *values,int *targets,int index) {
 int *value=values+index,*target=targets+index;
 if(*value<=*target) { *value+=7; if(*value>=*target) { *value=*target;cl1buf->delay=6;cl1buf->counter++; } }
 else { *value-=7; if(*value<=*target) { *value=*target;cl1buf->delay=6;cl1buf->counter++; } }
}
void stgclear1_set(int active) {
 Frame *frame=&stgclear_unit->frame;
 float *direction=(float*)cl1buf->model0,*position=(float*)cl1buf->model1,*camera=(float*)cl1buf->model2,*target=(float*)cl1buf->model3;
 int mode=gGameMode,changed,sum,total;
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
  changed=-1;
  switch(cl1buf->counter) {
  case 0:cl1buf->delay=6;cl1buf->counter++;break;
  case 1:case 3:case 5:case 7:if(--cl1buf->delay==0)cl1buf->counter++;break;
  case 2:changed=1;animate:
   animate_value(cl1buf->values,cl1buf->targets,changed);break;
  case 9:case 14:cl1buf->counter=-1;break;
  case 4:changed=2;goto animate;
  case 6:changed=4;goto animate;
  case 8:changed=5;goto animate;
  case 10:changed=1;force:cl1buf->values[changed]=cl1buf->targets[changed];cl1buf->counter++;break;
  case 11:changed=2;goto force;
  case 12:changed=4;goto force;
  case 13:changed=5;goto force;
  }
  if(changed>=0) {
   sum=cl1buf->values[1]+cl1buf->values[2]+cl1buf->values[4]+cl1buf->values[5];
   total=cl1buf->targets[1]+cl1buf->targets[2]+cl1buf->targets[4]+cl1buf->targets[5];
   if(total>=0) {
    if(sum>=cl1_data_max[6]) {cl1buf->counter=-1;cl1buf->values[changed]-=sum-cl1_data_max[6];sum=cl1_data_max[6];}
   } else {
    if(sum<=-cl1_data_max[6]) {cl1buf->counter=-1;cl1buf->values[changed]-=sum+cl1_data_max[6];sum=-cl1_data_max[6];}
   }
   g_strcpy2(cl1buf->text,cl1_moji[changed+7]);
   g_clear_font_moji(cl1buf->font,cl1buf->text_ids[changed]);
   cl1buf->text_ids[changed]=g_kPutNum3(cl1buf->font,cl1buf->text,cl1_mj_xy[changed+7],cl1buf->values[changed]);
   g_strcpy2(cl1buf->text,cl1_moji[13]);
   g_clear_font_moji(cl1buf->font,cl1buf->text_ids[6]);
   cl1buf->text_ids[6]=g_kPutNum3(cl1buf->font,cl1buf->text,cl1_mj_xy[13],sum);
  }
  g_set_briefing_back(cl1buf->backs[DW2_FRAME_PARITY]);
 }
}
