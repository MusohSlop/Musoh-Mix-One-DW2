#include "042_maindata.h"
#include "060_briefing.h"
#include "068_stgclear.h"
/* Europe runs at 50 Hz: frame counts are x5/6 there. */
#if DW2_PAL
#define FR(n) ((n)*5/6)
#define STG0_XY_W 9 /* Europe: cl0_mj_xy rows carry a ninth short */
/* Europe passes cl0_mj_xy[8] (an address, read as a nonzero flag) as the last argument of the
 * five heading lines: apparently cl0_mj_xy[i][8] was meant. */
#define STG0_MOJI_ARG(i) ((int)cl0_mj_xy[8])
#else
#define FR(n) (n)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && DW2_REGION >= DW2_REGION_EU
/* PC: a European release runs on the US timing (DW2_PAL 0) but keeps its own data: its cl0_mj_xy rows are nine
   shorts. Read with the US width (8), the fourth heading got the row before's size as its position and a width
   of 0, and KPuts wrapped the German "Kampfmoral" for ever (DE soak, stage clear, 2026-12-01). */
#define STG0_XY_W 9
#define STG0_MOJI_ARG(i) ((int)(__INTPTR_TYPE__)cl0_mj_xy[8])   /* (the low word on x86-64: a nonzero flag) */
#else
#define STG0_XY_W STG_XY_W
#define STG0_MOJI_ARG(i) 0
#endif
#endif

typedef unsigned long long u64;
/* Text buffers: France 1440/1008, Germany 1728/1728, 1440/864 elsewhere (later members move 288 / 2304 B). */
#if DW2_REGION == DW2_REGION_FR
#define STG0_MODE_N 1440
#define STG0_MOJI_N 1008
#elif DW2_REGION == DW2_REGION_DE
#define STG0_MODE_N 1728
#define STG0_MOJI_N 1728
#else
#define STG0_MODE_N 1440
#define STG0_MOJI_N 864
#endif
#if DW2_REGION == DW2_REGION_FR
#define STG0_REPLAY "REJOUER"
#define STG0_REPLAY_X 485
#else
#define STG0_REPLAY "REPLAY"
#define STG0_REPLAY_X 505
#endif
#if DW2_REGION == DW2_REGION_DE
extern void g_make_moji_vifgt2(u64 *, int, int, int, int, int, const char *, int, u64);
#endif
typedef float Matrix[4][4] __attribute__((aligned(16)));
typedef BfVec4 Vector;
typedef struct {u64 position,color;} GourVertex;
typedef struct {GourVertex vertex[4];u64 tail[2];} Gour;
typedef struct {u64 prefix[2],color,tail[5];} Sprite;
typedef struct {char vif[16];u64 tag[2];Sprite sprites[192];u64 gour_tag[2];char background[160];Gour gour[4];} Packet;
typedef struct {int handles[50],used[50];} Font;
typedef struct {
 char mode[2][STG0_MODE_N],moji[2][STG0_MOJI_N],env[2][144];Packet packet[2];char back[2][112];Font font;
 Matrix stage,stage_light,stage_color;Vector stage_rotation,stage_translation,camera,target;
 Matrix matrices[54];Vector rotation[54],position[54];Matrix light_matrices[54];
 float scale[54];
 int state,interpolation_tick,replay_frame,last_replay_frame,has_player,counts[2];
 int replay_index[2][12],leader_font_slots[2][12],indices[2][12],ranks[2][12],opponent[2][12];
 int stars[6][12],code[4][12],direction[4][12],power[6],flags[54],models[54];
 KyotenPos forts[29];char tail[12];
} StageClear;
typedef struct {short xy[4],uv[4],texture;} StarTemplate;
extern StageClear *cl0buf;
extern volatile int gResV_div;
extern short cl0_mj_xy[7][STG0_XY_W],cl0_g_xy[4][4];
extern StarTemplate cl0_star_xy[2];
extern const char *cl0_moji[5];
extern u64 GR_TAG[2],SPTEX_TAG[2];
extern void *memalign(unsigned,unsigned);
extern int FlushCache(int);
extern void g_init_font_moji(Font*),setup_View(void),SetView(void),make_stage_clip_matrix(void);
extern void g_init_briefing_stage(Matrix,Vector,Vector,Matrix,Matrix,int),g_init_briefing_camera(float*,float*),g_rot_briefing_stage(float*,float*),g_init_MatRotPos(Matrix,float*,float*);
extern void g_set_smallmap_kyoten(Matrix*,Vector*,Vector*,float*,int*,int*,KyotenPos*,Matrix*);
extern void g_set_DefMenuEnv(void*),g_make_mode_moji_vifgt(void*),g_make_moji_vifgt(u64*,int,int,int,const char*,int,u64),g_set_vifcode4(void*,unsigned);
extern void g_init_briefing_stagename_back(void*),init_gour(Gour*,int),g_ivector_SetInitData(int*,const short*,int),g_ivector_ADD_gScreen(int*),g_ivector_SLL_4(int*),g_set_GourXYZ(Gour*,int*,unsigned);
extern void g_init_SpriTex(Sprite*,int),g_set_SprtXYZ(Sprite*,int*,unsigned),g_set_SprtUV(Sprite*,int*),g_init_briefing_back(void*),g_set_briefing_stagename(Font*),g_IntMinMaxClip(int*,int,int),get_replaydata(int),set_leader_name(int);
extern int g_set_font_moji3(Font*,const char*,const short*,int);
extern char *g_stage_name(int,int,int,int);
/* MakePanel and MakeStar each own their int xy[4]: an inlined function's frame is a stack temporary whose
 * address is substituted into every use (Germany, with 16 bytes of outgoing arguments, shows addiu aN,sp,16 at
 * each call), and the two helpers reuse the one slot. A caller array passed as a parameter becomes a pseudo that
 * gcse and loop.c hoist and spill there. */
static inline void MakePanel(Gour *gour,const short *bounds,int colored){
 int xy[4];
 init_gour(gour,1);
 g_ivector_SetInitData(xy,bounds,gResV_div);
 g_ivector_ADD_gScreen(xy);g_ivector_SLL_4(xy);
 g_set_GourXYZ(gour,xy,0xfff8);
 if(colored){
  u64 first=0x180ffa0a0ULL,second=0x180600000ULL;
  gour->vertex[0].color=first;
  gour->vertex[1].color=second;
  gour->vertex[2].color=first;
  gour->vertex[3].color=second;
 }else{
  gour->vertex[3].color=0x100000000ULL;
  gour->vertex[2].color=0x100000000ULL;
  gour->vertex[1].color=0x100000000ULL;
  gour->vertex[0].color=0x100000000ULL;
 }
}
static inline void MakeStar(Sprite *sprite,int side,int j,int k){
 int xy[4];
     g_init_SpriTex(sprite, cl0_star_xy[side].texture + 80);
     g_ivector_SetInitData(xy, cl0_star_xy[side].xy, gResV_div);
     if (side == 0) {
      xy[0] += k * 8;
      xy[2] += k * 8;
     } else {
      xy[0] -= k * 8;
      xy[2] -= k * 8;
     }
     xy[1] += j * 24 / gResV_div;
     xy[3] += j * 24 / gResV_div;
     g_ivector_ADD_gScreen(xy);
     g_ivector_SLL_4(xy);
     g_set_SprtXYZ(sprite, xy, 0xfff8);
     g_ivector_SetInitData(xy, cl0_star_xy[side].uv, 1);
     g_ivector_SLL_4(xy);
     g_set_SprtUV(sprite, xy);
     sprite->color = 0x100000000ULL;
}
void stgclear0_init(void){
 int i,j,side;
 cl0buf=memalign(16,sizeof(StageClear));
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
 FlushCache(0);
#endif
 g_init_font_moji(&cl0buf->font);
 setup_View();SetView();make_stage_clip_matrix();
 g_init_briefing_stage(cl0buf->stage,cl0buf->stage_rotation,cl0buf->stage_translation,cl0buf->stage_light,cl0buf->stage_color,0);
 g_init_briefing_camera(cl0buf->camera,cl0buf->target);
 g_rot_briefing_stage(cl0buf->camera,cl0buf->target);
 for(i=0;i<54;++i){
  cl0buf->flags[i]=0;cl0buf->models[i]=0;
  g_init_MatRotPos(cl0buf->matrices[i],cl0buf->rotation[i],cl0buf->position[i]);
 }
 g_set_smallmap_kyoten(cl0buf->matrices,cl0buf->rotation,cl0buf->position,cl0buf->scale,cl0buf->models,cl0buf->flags,cl0buf->forts,cl0buf->light_matrices);
 cl0buf->state=0;
 for(i=0;i<2;++i){
  Packet *packet;
  Sprite *sprite;
  g_set_DefMenuEnv(cl0buf->env[i]);
  g_make_mode_moji_vifgt(cl0buf->mode[i]);
  #if DW2_REGION == DW2_REGION_DE
  /* Germany: the longer title uses g_make_moji_vifgt2 with a 14 x 20 glyph size. */
  g_make_moji_vifgt2((u64 *)cl0buf->moji[i],1,457,48,14,20,"WIEDERHOLUNG",12,81);
#else
  g_make_moji_vifgt((u64 *)cl0buf->moji[i],1,STG0_REPLAY_X,48,STG0_REPLAY,sizeof(STG0_REPLAY)-1,81);
#endif
  packet=&cl0buf->packet[i];
  g_set_vifcode4(packet,sizeof(Packet));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no GIF tag */
#else
  packet->gour_tag[0]=GR_TAG[0]+6;packet->gour_tag[1]=GR_TAG[1];
#endif
  g_init_briefing_stagename_back(packet->background);
  {
   Gour *gour;
   for(j=0,gour=&packet->gour[0];j<2;++j,++gour)MakePanel(gour,cl0_g_xy[j],1);
   for(j=0,gour=&packet->gour[2];j<2;++j,++gour)MakePanel(gour,cl0_g_xy[j+2],0);
  }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no GIF tag (the page's recorder says the tags as calls) */
#else
  packet->tag[0]=SPTEX_TAG[0]+192;
  packet->tag[1]=(SPTEX_TAG[1]&~15ULL)|7;
#endif
  sprite=packet->sprites;
  for (side = 0; side < 2; side++) {
   for (j = 0; j < 12; j++) {
    int k;
    for (k = 0; k < 8; k++) {
     MakeStar(sprite,side,j,k);
     ++sprite;
    }
   }
  }
  g_init_briefing_back(cl0buf->back[i]);
 }
 g_set_briefing_stagename(&cl0buf->font);
 for(i=0;i<5;++i)g_set_font_moji3(&cl0buf->font,cl0_moji[i],cl0_mj_xy[i],STG0_MOJI_ARG(i));
 for(i=0;i<2;++i){
  Font *font=&cl0buf->font;
  const char *name=g_stage_name(i,-1,-1,1);
  g_set_font_moji3(font,name,cl0_mj_xy[i+5],STG_STNAME_ARG);
 }
 cl0buf->last_replay_frame=maindata.time/FR(1800);
 g_IntMinMaxClip(&cl0buf->last_replay_frame,0,199);
 i = 0;
 do {
  int next = i + 1;
  for (j = 11; j >= 0; --j)
   cl0buf->leader_font_slots[i][j] = -1;
  i = next;
 } while (i < 2);
 get_replaydata(0);set_leader_name(0);set_leader_name(1);
}
