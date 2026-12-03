#include "region.h"
#include "054_charsel.h"
/* Europe: the disc sectors moved (header 054_charsel.h holds the JP/US values). */
#if DW2_REGION >= DW2_REGION_EU
#undef SSEL_BACK_SECTOR
#define SSEL_BACK_SECTOR DW2_SECTOR(0xe2cf)
#undef SSEL_NAME_SECTOR
#define SSEL_NAME_SECTOR DW2_SECTOR(0xe2be)
#endif
typedef unsigned long long u64;
typedef struct GlyphPacket { u64 words[18]; } GlyphPacket;
typedef struct MenuPacket {
 unsigned command, address, pad, vif;
 u64 tag[2], registers[14];
} MenuPacket;
typedef struct Sprite { u64 texture, primitive, color, uv0, xyz0, uv1, xyz1, pad; } Sprite;
typedef struct Gour { u64 primitive; struct { u64 rgba, xyz; } v[4]; u64 pad; } Gour;
typedef struct GourT { u64 texture, pad; struct { u64 color; u64 uv, xyz; } v[4]; } GourT;
typedef struct Triangle {
 u64 prim;
 u64 c0; unsigned short x0,y0; unsigned z0;
 u64 c1; unsigned short x1,y1; unsigned z1;
 u64 c2; unsigned short x2,y2; unsigned z2;
 u64 pad;
} Triangle;
typedef struct Packet {
 u64 vif[2];
 u64 tag0[2]; Sprite back;
 u64 tag1[2]; Gour waku;
 u64 tag2[2]; Sprite spr[11];
 u64 tag3[2]; GourT gt[4];
 u64 tag4[2]; Triangle tri;
 u64 tag5[2]; Sprite fog[12];
 u64 tag6[2]; Gour sel[4];
} Packet;
typedef struct StageSelectWork {
 MenuPacket environment[2];
 Packet packet[2];
 GlyphPacket title[2][SSEL_TITLE_N], subtitle[2][SSEL_SUB_N], mode[2][SSEL_MODE_N];
 char font[0x190];
 int timer, previous, current, direction, frame, pad;
 u64 texture[8];
 int fog_phase[3];
} StageSelectWork;
#define stage_work ((StageSelectWork *)ssel_buff)

typedef struct FileSec {int sector,size,pad[2];} FileSec;
extern FileSec ststill_file_sec[8],stfog_file_sec[3];
extern unsigned char can_use_stage[8];
extern u64 SPTEX_TAG[2],GR_TAG[2],GT_TAG[2],FL3_TAG[2];

extern short ss_init_fogdata0[4][4],ss_init_fogdata1[12][4];
extern int *gulClutData;
extern void *memalign(unsigned int,unsigned int);
extern void FlushCache(int),free(void *);
extern void *sec_read(int,int);
extern u64 load_tim(void *,unsigned short,unsigned short,int,int,int);
extern int check_can_play_stage(int);
extern void g_set_DefMenuEnv(MenuPacket *);
extern void g_make_moji_vifgt(u64 *,int,int,int,const char *,int,u64),g_make_mode_moji_vifgt(u64 *);
#if DW2_REGION >= DW2_REGION_EU
extern void g_make_moji_vifgt2(u64 *,int,int,int,int,int,const char *,int,u64);
#endif
extern void g_set_vifcode4(void *,int),init_spritex(void *,u64,int),g_ivector_SetInitData(int *,short *,int),g_ivector_SLL_4(int *);
extern void g_set_SprtXYZ(void *,int *,int),g_set_SprtUV(void *,int *),init_gour(void *,int),ss_set_waku_def(int *);
extern void g_set_GourXYZ(void *,int *,int),g_init_SpriTex(void *,int),ss_set_stname_marker_def(int *,int);
extern void g_init_GourTex(void *,int),g_set_GourtXYZ(void *,int *,int),g_set_GourtUV(void *,int *);
extern void g_SelLR_init(void *,void *,short *,int,int),g_init_font_moji(void *);
static __inline__ void triangle_rect(Triangle *tri)
{
    int triangle[4] __attribute__((aligned(16)));
    triangle[0] = stage_point_data[stage_work->current][0];
    triangle[1] = stage_point_data[stage_work->current][1] / gResV_div;
    triangle[2] = ss_init_data[99] - 8;
    triangle[3] = (ss_init_data[100] - 8) / gResV_div;
    g_ivector_ADD_gScreen(triangle);
    g_ivector_SLL_4(triangle);
    tri->x0 = triangle[0];
    tri->y0 = triangle[1];
    tri->z0 = 65528;
    tri->x1 = triangle[2];
    tri->y1 = triangle[3];
    tri->z1 = 65528;
    tri->x2 = triangle[2] + 384;
    tri->y2 = triangle[3];
    tri->z2 = 65528;
}
static __inline__ void sprt_fog(Sprite *p, short *xy, short *uv, int z)
{
    int v[4] __attribute__((aligned(16)));
    g_ivector_SetInitData(v,xy,gResV_div);g_ivector_ADD_gScreen(v);g_ivector_SLL_4(v);
    g_set_SprtXYZ(p,v,z);
    g_ivector_SetInitData(v,uv,1);g_ivector_SLL_4(v);
    g_set_SprtUV(p,v);
}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the select packet's GIF tags are not written (its recorders read the words after them) */
static __inline__ void sptex_tag(u64 *tag, int n)
{
    (void)tag, (void)n;
}
#else
static __inline__ void sptex_tag(u64 *tag, int n)
{
    tag[0] = SPTEX_TAG[0] + n;
    tag[1] = (SPTEX_TAG[1] & ~15ULL) | 7;
}
#endif
static __inline__ void gour_col(Gour *p, u64 c)
{
    p->v[3].rgba = c; p->v[2].rgba = c; p->v[1].rgba = c; p->v[0].rgba = c;
}
static __inline__ void gourt_col(GourT *p, u64 c)
{
    p->v[3].color = c; p->v[2].color = c; p->v[1].color = c; p->v[0].color = c;
}

static __inline__ void fog_init(Sprite *p, u64 *fg, int *phase, u64 *tag)
{
  int i,k;
  sptex_tag(tag,12);
  for (i = 0; i < 3; i++) {
   phase[i]=(2-i)*43+1;
   for (k = 0; k < 4; k++, p++) {
    init_spritex(p,fg[i],1);
    p->texture=(p->texture&0xfff8001fffffffffULL)|(*(u64 *)((char *)gulClutData+0x2560)>>6<<37);
    sprt_fog(p,ss_init_fogdata0[k],ss_init_fogdata1[i],0xfff4);
    p->color=((u64)(phase[i]&0x3f)<<24)|0x100707070ULL;
   }
  }
}
void init_stagesel(void)
{
 u64 fog[3];
 int iv[4];
 u64 tim_a,tim_b;
 void *file;
 int i,j,n;
 Sprite *p;
 Gour *g;
 GourT *t;
 Triangle *tri;
#if DW2_REGION >= DW2_REGION_EU
 /* FAKEMATCH: dead stores (flow deletes them) that only raise the insn count at gcse time, so the PRE hash
    table has 301 buckets and the spilled reaching registers (pk+1456, fog, tag6, sel, iv, i+1) are created
    and given stack slots in the original order. */
 j=0;n=0;p=0;g=0;t=0;file=0;tim_a=0;tim_b=0;
#endif
 ssel_buff=memalign(16,0x2ee0 + 288 * (SSEL_TITLE_N + SSEL_SUB_N + SSEL_MODE_N - 21));
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
 FlushCache(0);
#endif
 stage_work->frame=30;
 file=sec_read(SSEL_BACK_SECTOR,0x61);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
 FlushCache(0);
#endif
 tim_a=load_tim(file,0,0,0x22,0x105,0);free(file);
 file=sec_read(SSEL_NAME_SECTOR,SSEL_NAME_SIZE);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
 FlushCache(0);
#endif
 tim_b=load_tim(file,0,0,0x2b,0x129,0);free(file);
 for(i=0;i<8;i++){
  file=sec_read(ststill_file_sec[i].sector,ststill_file_sec[i].size);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
  FlushCache(0);
#endif
  stage_work->texture[i]=load_tim(file,0,0,i+0x23,i+0x106,0);free(file);
  if(check_can_play_stage(i))can_use_stage[i]=1;else can_use_stage[i]=0;
 }
 for(i=0;i<3;i++){
  file=sec_read(stfog_file_sec[i].sector,stfog_file_sec[i].size);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
  FlushCache(0);
#endif
  fog[i]=load_tim(file,(i<<7)&0x80,(i<<6)&0x80,0x2c,i+0x12a,0);free(file);
 }
 stage_work->timer=0;
 stage_work->current=0;
 for(i=0;i<2;i++){
#if DW2_REGION < DW2_REGION_EU
  Packet *pk;
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
  FlushCache(0);
#endif
  g_set_DefMenuEnv(&stage_work->environment[i]);
#if DW2_REGION >= DW2_REGION_EU
  /* Europe: the titles use g_make_moji_vifgt2 with an explicit 32 x 32 glyph size. */
  g_make_moji_vifgt2(stage_work->title[i][0].words,2,0x10,0x14,SEL_TITLE_SIZE,32,SSEL_TITLE_TEXT,SSEL_TITLE_N,0x51);
  g_make_moji_vifgt2(stage_work->subtitle[i][0].words,2,SEL_SUB_X,0x38,SEL_TITLE_SIZE,32,SEL_SUB_TEXT,SSEL_SUB_N,0x51);
#else
  g_make_moji_vifgt(stage_work->title[i][0].words,2,0x10,0x14,"STAGE",5,0x51);
  g_make_moji_vifgt(stage_work->subtitle[i][0].words,2,0x80,0x38,"SELECT",6,0x51);
#endif
  g_make_mode_moji_vifgt(stage_work->mode[i][0].words);
#if DW2_REGION >= DW2_REGION_EU
  /* Europe: pk lives in an inner block opened after the title packets (its pseudo follows theirs). */
  {
  Packet *pk;
#endif
  pk=&stage_work->packet[i];
  g_set_vifcode4(pk,0xa10);
  sptex_tag(pk->tag0,1);
  p=&pk->back;
  init_spritex(p,tim_a,1);
  g_ivector_SetInitData(iv,ss_init_data,gResV_div);g_ivector_ADD_gScreen(iv);g_ivector_SLL_4(iv);
  g_set_SprtXYZ(p,iv,0xfff0);
  g_ivector_SetInitData(iv,ss_init_data+4,1);g_ivector_SLL_4(iv);
  g_set_SprtUV(p,iv);
  p->color=0x180b0b0b0ULL;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no GIF tag */
#else
  pk->tag1[0]=GR_TAG[0]+1;pk->tag1[1]=GR_TAG[1];
#endif
  g=&pk->waku;
  init_gour(g,1);
  ss_set_waku_def(iv);g_ivector_SLL_4(iv);
  g_set_GourXYZ(g,iv,0xfff8);
  gour_col(g,0x14080ffffULL);
  sptex_tag(pk->tag2,11);
  p=pk->spr;
  for(j=1;j<12;j++,p++){
   n=j*9;
   if(j==9)init_spritex(p,tim_b,1);
   else if(j==11)init_spritex(p,stage_work->texture[stage_work->current],1);
   else g_init_SpriTex(p,ss_init_data[n+8]+0x50);
   p->color=0x180808080ULL;
#if DW2_REGION >= DW2_REGION_US
   if(j==9)ss_set_stname_marker_def(iv,j);
#else
   if((unsigned)(j-9)<2)ss_set_stname_marker_def(iv,j);
#endif
   else{g_ivector_SetInitData(iv,ss_init_data+n,gResV_div);g_ivector_ADD_gScreen(iv);}
   g_ivector_SLL_4(iv);
   g_set_SprtXYZ(p,iv,0xfff8);
   g_ivector_SetInitData(iv,ss_init_data+4+n,1);g_ivector_SLL_4(iv);
   g_set_SprtUV(p,iv);
   if((unsigned)(j-1)<8){
    if(can_use_stage[j-1])p->color=0x180606060ULL;
    else p->color=0x100303030ULL;
   }
  }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no GIF tag */
#else
  pk->tag3[0]=GT_TAG[0]+4;pk->tag3[1]=(GT_TAG[1]&~0xfULL)|7;
#endif
  t=pk->gt;
  for(j=12;j<16;j++,t++){
   n=j*9;
   g_init_GourTex(t,ss_init_data[n+8]+0x50);
   g_ivector_SetInitData(iv,ss_init_data+n,gResV_div);g_ivector_ADD_gScreen(iv);g_ivector_SLL_4(iv);
   g_set_GourtXYZ(t,iv,0xfff8);
   g_ivector_SetInitData(iv,ss_init_data+4+n,1);g_ivector_SLL_4(iv);
   g_set_GourtUV(t,iv);
   gourt_col(t,0x180404040ULL);
  }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no GIF tag */
#else
  pk->tag4[0]=FL3_TAG[0]+1;pk->tag4[1]=FL3_TAG[1];
#endif
  tri=&pk->tri;
tri->prim=0x34b;  tri->c0=0x18080ffffULL;tri->c1=0x14080ffffULL;tri->c2=0x14080ffffULL;
  triangle_rect(tri);
  fog_init(pk->fog,fog,stage_work->fog_phase,pk->tag5);
  g_SelLR_init(pk->tag6,pk->sel,ss_init_data+0x6c,4,0xffff);
#if DW2_REGION >= DW2_REGION_EU
  }
#endif
 }
 g_init_font_moji(stage_work->font);
}
