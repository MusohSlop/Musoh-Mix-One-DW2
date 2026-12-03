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
extern struct Clear2*cl2buf;extern int cl2_data_max;extern u64 SPTEX_TAG[2];extern short bf_s_xy[18][9],cl2_mj_xy[13][STG_XY_W],cl2_g_xy[];extern const char*cl2_moji[9];
extern int set_general_name_id(int);extern void g_init_SpriTex(void*,int),g_set_SprtXYZ(void*,int*,unsigned),g_set_SprtUV(void*,int*),stgclear2_set_bu_kai(void);extern int stgclear2_set_go_param(int),stgclear2_set_goei(int);
void stgclear2_init(void){int xy[4],i,j;struct Packet2*p;struct Sprite64*spr;struct Gour*g;
cl2buf=memalign(16,sizeof(struct Clear2));
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
FlushCache(0);
#endif
setup_View();stgclear_model_init(cl2buf->model2,cl2buf->model3,cl2buf->model0,cl2buf->model1);
i=maindata[0x3de8/4]+maindata[0x3de4/4];g_IntMinMaxClip(&i,-cl2_data_max,cl2_data_max);cl2buf->values[0]=i;set_general_name_id(i);
j=maindata[0x3de0/4];g_IntMinMaxClip(&j,-cl1_data_max[6],cl1_data_max[6]);i+=j;g_IntMinMaxClip(&i,0,99999);cl2buf->total=i;
cl2buf->name_id=((unsigned char*)maindata)[0x3e90];cl2buf->button=maindata[0x3e04/4];cl2buf->stats[0]=maindata[0x3ddc/4];cl2buf->stats[1]=maindata[0x3dd4/4];cl2buf->stats[2]=maindata[0x3dd8/4];stgclear2_set_go_param(1);g_init_font_moji(cl2buf->font);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
for(i=0;i<2;i++){g_set_DefMenuEnv(cl2buf->env[i]);g_make_mode_moji_vifgt(cl2buf->modes[i]);p=&cl2buf->packets[i];g_set_vifcode4(p,1440);
#else
for(i=0;i<2;i++){g_set_DefMenuEnv(cl2buf->env[i]);g_make_mode_moji_vifgt(cl2buf->modes[i]);p=&cl2buf->packets[i];g_set_vifcode4(p,1440);p->tag[0]=SPTEX_TAG[0]+18;p->tag[1]=(SPTEX_TAG[1]&~15ULL)|7;
#endif
for(j=0;j<18;j++){spr=&p->sprites[j];g_init_SpriTex(spr,bf_s_xy[j][8]+80);g_ivector_SetInitData(xy,(int*)bf_s_xy[j],gResV_div);STG_BF_Y(xy);switch(j){case 6:xy[2]=xy[0]+cl2buf->stats[0]*21/400*6;break;case 7:xy[2]=xy[0]+cl2buf->stats[1]*21/255*6;break;case 8:xy[2]=xy[0]+cl2buf->stats[2]*21/255*6;break;case 9:xy[2]=xy[0]+cl2buf->stats[3]*21/400*6;break;case 10:xy[2]=xy[0]+cl2buf->stats[4]*21/255*6;break;case 11:xy[2]=xy[0]+cl2buf->stats[5]*21/255*6;break;}g_ivector_ADD_gScreen(xy);g_ivector_SLL_4(xy);g_set_SprtXYZ(spr,xy,0xfff8);g_ivector_SetInitData(xy,(int*)&bf_s_xy[j][4],1);g_ivector_SLL_4(xy);g_set_SprtUV(spr,xy);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
g_init_briefing_stagename_back(p->base.background);g=&p->base.gour;init_gour(g,1);g_ivector_SetInitData(xy,(int*)cl2_g_xy,gResV_div);g_ivector_ADD_gScreen(xy);g_ivector_SLL_4(xy);g_set_GourXYZ(g,xy,0xfff8);g->q[1]=0x180ffa0a0ULL;g->q[3]=0x180600000ULL;g->q[5]=0x180ffa0a0ULL;g->q[7]=0x180600000ULL;g_init_briefing_back(cl2buf->backs[i]);}
#else
p->base.tag[0]=GR_TAG[0]+3;p->base.tag[1]=GR_TAG[1];g_init_briefing_stagename_back(p->base.background);g=&p->base.gour;init_gour(g,1);g_ivector_SetInitData(xy,(int*)cl2_g_xy,gResV_div);g_ivector_ADD_gScreen(xy);g_ivector_SLL_4(xy);g_set_GourXYZ(g,xy,0xfff8);g->q[1]=0x180ffa0a0ULL;g->q[3]=0x180600000ULL;g->q[5]=0x180ffa0a0ULL;g->q[7]=0x180600000ULL;g_init_briefing_back(cl2buf->backs[i]);}
#endif
g_set_briefing_stagename(cl2buf->font);j=0;for(i=0;i<9;i++){short*pos=cl2_mj_xy[i];if(i<7||i>8)g_set_font_moji3(cl2buf->font,cl2_moji[i],pos,0);else{g_strcpy2(cl2buf->text,cl2_moji[i]);cl2buf->text_ids[j]=g_kPutNum3(cl2buf->font,cl2buf->text,pos,cl2buf->values[j]);j++;}}
g_set_font_moji3(cl2buf->font,chara_name[cl2buf->name_id],cl2_mj_xy[9],0);cl2buf->field=cl2buf->button=-1;stgclear2_set_bu_kai();for(i=0;i<2;i++)cl2buf->goei[i]=-1;stgclear2_set_goei(1);cl2buf->counter=0;
}
