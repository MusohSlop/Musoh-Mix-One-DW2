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
#if DW2_REGION >= DW2_REGION_EU
#define STG_BF_Y(v) ((v)[1]+=12,(v)[3]+=12) /* PAL: the bf_s_xy sprites are 12 lines lower */
#else
#define STG_BF_Y(v) ((void)0)
#endif
typedef unsigned long long u64;
struct Gour{u64 q[10];};struct Packet{char vif[16];u64 tag[2];struct Gour gour;char background[160];};
struct Clear1{char modes[2][STG_MODE_N],env[2][144];struct Packet packets[2];char backs[2][112],font[464],model0[16],model1[16],model2[16],model3[16],text[STG_TEXT_N];int count,pages,items[19],unused,values[7],targets[7],text_ids[7],counter;char pad[16];};
extern struct Clear1*cl1buf;extern int maindata[],cl1_data_max[7],cl1_xy[],gResV_div;extern short cl1_mj_xy[14][6];extern const char*cl1_moji[14],*chara_name[];extern u64 GR_TAG[2];
extern void*memalign(unsigned,unsigned);extern void FlushCache(int),setup_View(void),stgclear_model_init(void*,void*,void*,void*),g_IntMinMaxClip(int*,int,int),g_init_font_moji(void*),g_set_DefMenuEnv(void*),g_make_mode_moji_vifgt(void*),g_set_vifcode4(void*,int),g_init_briefing_stagename_back(void*),init_gour(void*,int),g_ivector_SetInitData(int*,int*,int),g_ivector_ADD_gScreen(int*),g_ivector_SLL_4(int*),g_set_GourXYZ(void*,int*,unsigned),g_init_briefing_back(void*),g_set_briefing_stagename(void*),g_strcpy2(char*,const char*),g_kWindowCol(int,int);
extern int g_set_font_moji3(void*,const char*,const short*,int),g_kPutNum3(void*,const char*,const short*,int),g_set_font_moji(void*,const char*,int,int,int,int,int);
struct Sprite64{char data[64];};struct Packet2{struct Packet base;u64 tag[2];struct Sprite64 sprites[18];};
struct Clear2{char modes[2][STG_MODE_N],env[2][144];struct Packet2 packets[2];char backs[2][112],font[464],model0[16],model1[16],model2[16],model3[16],text[STG_TEXT_N];int values[2],total,unused1,text_ids[2],name_id,button,unused2[4],stats[6],counter,unused3,field,goei[2],unused4;};
extern struct Clear2*cl2buf;extern int cl2_data_max;extern u64 SPTEX_TAG[2];extern short bf_s_xy[18][9],cl2_mj_xy[13][6],cl2_g_xy[];extern const char*cl2_moji[9];
extern int set_general_name_id(int);extern void g_init_SpriTex(void*,int),g_set_SprtXYZ(void*,int*,unsigned),g_set_SprtUV(void*,int*),stgclear2_set_bu_kai(void);extern int stgclear2_set_go_param(int),stgclear2_set_goei(int);
void stgclear2_set_gauge(int frame){
 int xy[4],j;struct Packet2 *p=&cl2buf->packets[frame];
 for(j=6;j<12;j++){
  struct Sprite64 *spr=&p->sprites[j];
  g_ivector_SetInitData(xy,(int*)bf_s_xy[j],gResV_div);STG_BF_Y(xy);
switch(j){case 6:xy[2]=xy[0]+cl2buf->stats[0]*21/400*6;break;case 7:xy[2]=xy[0]+cl2buf->stats[1]*21/255*6;break;case 8:xy[2]=xy[0]+cl2buf->stats[2]*21/255*6;break;case 9:xy[2]=xy[0]+cl2buf->stats[3]*21/400*6;break;case 10:xy[2]=xy[0]+cl2buf->stats[4]*21/255*6;break;case 11:xy[2]=xy[0]+cl2buf->stats[5]*21/255*6;break;}
  g_ivector_ADD_gScreen(xy);g_ivector_SLL_4(xy);g_set_SprtXYZ(spr,xy,0xfff8);
 }
}
