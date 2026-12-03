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
/* Character-name glyph width: France 10, Germany 9 (longer names), 14 elsewhere. */
#if DW2_REGION == DW2_REGION_FR
#define STG_NAME_W 10
#elif DW2_REGION == DW2_REGION_DE
#define STG_NAME_W 9
#else
#define STG_NAME_W 14
#endif
/* Europe runs at 50 Hz: frame counts are x5/6 there. */
#if DW2_PAL
#define FR(n) ((n)*5/6)
#define STG_NAME_Y 156 /* PAL: the character name list is 24 lines lower */
#else
#define FR(n) (n)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && DW2_REGION >= DW2_REGION_EU
#define STG_NAME_Y 156 /* PC: a European release keeps its 512-line picture at the US timing */
#else
#define STG_NAME_Y 132
#endif
#endif
typedef unsigned long long u64;
struct Gour{u64 q[10];};struct Packet{char vif[16];u64 tag[2];struct Gour gour;char background[160];};
struct Clear1{char modes[2][STG_MODE_N],env[2][144];struct Packet packets[2];char backs[2][112],font[464],model0[16],model1[16],model2[16],model3[16],text[STG_TEXT_N];int count,pages,items[19],unused,values[7],targets[7],text_ids[7],counter;char pad[16];};
extern struct Clear1*cl1buf;extern int maindata[],cl1_data_max[7],cl1_xy[],gResV_div;extern short cl1_mj_xy[14][STG_XY_W];extern const char*cl1_moji[14],*chara_name[];extern u64 GR_TAG[2];
extern void*memalign(unsigned,unsigned);extern void FlushCache(int),setup_View(void),stgclear_model_init(void*,void*,void*,void*),g_IntMinMaxClip(int*,int,int),g_init_font_moji(void*),g_set_DefMenuEnv(void*),g_make_mode_moji_vifgt(void*),g_set_vifcode4(void*,int),g_init_briefing_stagename_back(void*),init_gour(void*,int),g_ivector_SetInitData(int*,int*,int),g_ivector_ADD_gScreen(int*),g_ivector_SLL_4(int*),g_set_GourXYZ(void*,int*,unsigned),g_init_briefing_back(void*),g_set_briefing_stagename(void*),g_strcpy2(char*,const char*),g_kWindowCol(int,int);
extern int g_set_font_moji3(void*,const char*,const short*,int),g_kPutNum3(void*,const char*,const short*,int),g_set_font_moji(void*,const char*,int,int,int,int,int);
extern int g_set_font_mojiF(void*,const char*,int,int,int,int,int,int,int,int);
void stgclear1_init(void){int xy[4],value;int i,j;struct Packet*p;struct Gour*g;
cl1buf=memalign(16,sizeof(struct Clear1));
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
FlushCache(0);
#endif
setup_View();stgclear_model_init(cl1buf->model2,cl1buf->model3,cl1buf->model0,cl1buf->model1);
value=maindata[0x3dcc/4];g_IntMinMaxClip(&value,0,cl1_data_max[0]);cl1buf->values[0]=cl1buf->targets[0]=value;
value=maindata[0x3dec/4];g_IntMinMaxClip(&value,0,cl1_data_max[1]);cl1buf->values[1]=0;cl1buf->targets[1]=value;
value=0;for(i=0;i<19;i++){if(maindata[0x3d80/4+i]<256){cl1buf->items[i]=maindata[0x3d80/4+i];value++;}}
{int count=value;cl1buf->count=count;cl1buf->pages=(count+3)/4;}
value=maindata[0x3df0/4];g_IntMinMaxClip(&value,0,cl1_data_max[2]);cl1buf->values[2]=0;cl1buf->targets[2]=value;
value=maindata[0x3e64/4]/FR(60);g_IntMinMaxClip(&value,0,cl1_data_max[3]);cl1buf->values[3]=cl1buf->targets[3]=value;
value=maindata[0x3df4/4];g_IntMinMaxClip(&value,-1600,cl1_data_max[4]);cl1buf->values[4]=0;cl1buf->targets[4]=value;
value=maindata[0x3df8/4];g_IntMinMaxClip(&value,-cl1_data_max[5],cl1_data_max[5]);cl1buf->values[5]=0;cl1buf->targets[5]=value;
value=maindata[0x3de0/4];g_IntMinMaxClip(&value,-cl1_data_max[6],cl1_data_max[6]);cl1buf->values[6]=0;cl1buf->targets[6]=value;
g_init_font_moji(cl1buf->font);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
for(i=0;i<2;i++){g_set_DefMenuEnv(cl1buf->env[i]);g_make_mode_moji_vifgt(cl1buf->modes[i]);p=&cl1buf->packets[i];g_set_vifcode4(p,272);g_init_briefing_stagename_back(p->background);g=&p->gour;init_gour(g,1);g_ivector_SetInitData(xy,cl1_xy,gResV_div);g_ivector_ADD_gScreen(xy);g_ivector_SLL_4(xy);g_set_GourXYZ(g,xy,0xfff8);g->q[1]=0x180ffa0a0ULL;g->q[3]=0x180600000ULL;g->q[5]=0x180ffa0a0ULL;g->q[7]=0x180600000ULL;g_init_briefing_back(cl1buf->backs[i]);}
#else
for(i=0;i<2;i++){g_set_DefMenuEnv(cl1buf->env[i]);g_make_mode_moji_vifgt(cl1buf->modes[i]);p=&cl1buf->packets[i];g_set_vifcode4(p,272);p->tag[0]=GR_TAG[0]+3;p->tag[1]=GR_TAG[1];g_init_briefing_stagename_back(p->background);g=&p->gour;init_gour(g,1);g_ivector_SetInitData(xy,cl1_xy,gResV_div);g_ivector_ADD_gScreen(xy);g_ivector_SLL_4(xy);g_set_GourXYZ(g,xy,0xfff8);g->q[1]=0x180ffa0a0ULL;g->q[3]=0x180600000ULL;g->q[5]=0x180ffa0a0ULL;g->q[7]=0x180600000ULL;g_init_briefing_back(cl1buf->backs[i]);}
#endif
g_set_briefing_stagename(cl1buf->font);
for(i=0,j=0;i<14;i++){short*pos=cl1_mj_xy[i];if(i<7||i>13){g_set_font_moji3(cl1buf->font,cl1_moji[i],pos,0);}else{g_strcpy2(cl1buf->text,cl1_moji[i]);if(i!=10)cl1buf->text_ids[j]=g_kPutNum3(cl1buf->font,cl1buf->text,pos,cl1buf->values[j]);else{value=cl1buf->values[j];g_IntMinMaxClip(&value,0,cl1_data_max[j]);cl1buf->text[5]+=value%10;value/=10;cl1buf->text[4]+=value%6;value/=6;cl1buf->text[1]+=value%10;cl1buf->text[0]+=value/10;cl1buf->text_ids[j]=g_set_font_moji3(cl1buf->font,cl1buf->text,pos,0);}j++;}}
g_kWindowCol(15,15);for(i=0;i<cl1buf->count;i++)
#if DW2_REGION >= DW2_REGION_US
g_set_font_mojiF(cl1buf->font,chara_name[cl1buf->items[i]],32+(i%2)*188,STG_NAME_Y+(i/2)*16,210,16,STG_NAME_W,16,0,0);
#else
g_set_font_moji(cl1buf->font,chara_name[cl1buf->items[i]],32+(i%4)*68,132+(i/4)*24,60,20,1);
#endif
cl1buf->counter=0;
}
