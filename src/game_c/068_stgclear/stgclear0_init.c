typedef unsigned long long u64;
typedef struct {float values[16];} Matrix;
typedef struct {float values[4];} Vector;
typedef struct {u64 position,color;} GourVertex;
typedef struct {GourVertex vertex[4];u64 tail[2];} Gour;
typedef struct {u64 prefix[2],color,tail[5];} Sprite;
typedef struct {char vif[16];u64 tag[2];Sprite sprites[192];u64 gour_tag[2];char background[160];Gour gour[4];} Packet;
typedef struct {int handles[50],used[50];} Font;
typedef struct {
 char mode[2][1440],moji[2][864],env[2][144];Packet packet[2];char back[2][112];Font font;
 Matrix stage,matrix,clip;Vector v0,v1,camera,rotation;
 Matrix matrices[54];Vector pos[54],rot[54];Matrix objects[54];
 int map[54],state,field9d4c,field9d50,time,has_player,counts[2];
 int replay_index[2][12],leaders[2][12],indices[2][12],ranks[2][12],opponent[2][12];
 int stars[6][12],code[4][12],direction[4][12],power[6],flags[54],models[54];char tail[244];
} StageClear;
typedef struct {short xy[4],uv[4],texture;} StarTemplate;
typedef struct {char prefix[0x3e64];int frames;} MainData;
extern StageClear *cl0buf;
extern MainData maindata;
extern volatile int gResV_div;
extern short cl0_mj_xy[][6],cl0_g_xy[][4];
extern StarTemplate cl0_star_xy[2];
extern char stgclear_unit[];
extern const char *cl0_moji[];
extern u64 GR_TAG[2],SPTEX_TAG[2];
extern void *memalign(unsigned,unsigned);
extern void FlushCache(int),g_init_font_moji(Font*),setup_View(void),SetView(void),make_stage_clip_matrix(void);
extern void g_init_briefing_stage(Matrix*,Vector*,Vector*,Matrix*,Matrix*,int),g_init_briefing_camera(Vector*,Vector*),g_rot_briefing_stage(Vector*,Vector*),g_init_MatRotPos(Matrix*,Vector*,Vector*);
extern void g_set_smallmap_kyoten(Matrix*,Vector*,Vector*,int*,int*,int*,void*,Matrix*);
extern void g_set_DefMenuEnv(void*),g_make_mode_moji_vifgt(void*),g_make_moji_vifgt(u64*,int,int,int,const char*,int,u64),g_set_vifcode4(void*,unsigned);
extern void g_init_briefing_stagename_back(void*),init_gour(Gour*,int),g_ivector_SetInitData(int*,const short*,int),g_ivector_ADD_gScreen(int*),g_ivector_SLL_4(int*),g_set_GourXYZ(Gour*,int*,unsigned);
extern void g_init_SpriTex(Sprite*,int),g_set_SprtXYZ(Sprite*,int*,unsigned),g_set_SprtUV(Sprite*,int*),g_init_briefing_back(void*),g_set_briefing_stagename(Font*),g_IntMinMaxClip(int*,int,int),get_replaydata(int),set_leader_name(int);
extern int g_set_font_moji3(Font*,const char*,const short*,int);
extern const char *g_stage_name(int,int,int,int);
static inline void MakePanel(Gour *gour,const short *bounds,int *xy,int colored){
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
void stgclear0_init(void){
 int xy[4],i,j,side,column;
 cl0buf=memalign(16,sizeof(StageClear));
 FlushCache(0);
 g_init_font_moji(&cl0buf->font);
 setup_View();SetView();make_stage_clip_matrix();
 g_init_briefing_stage(&cl0buf->stage,&cl0buf->v0,&cl0buf->v1,&cl0buf->matrix,&cl0buf->clip,0);
 g_init_briefing_camera(&cl0buf->camera,&cl0buf->rotation);
 g_rot_briefing_stage(&cl0buf->camera,&cl0buf->rotation);
 for(i=0;i<54;++i){
  cl0buf->flags[i]=0;cl0buf->models[i]=0;
  g_init_MatRotPos(&cl0buf->matrices[i],&cl0buf->pos[i],&cl0buf->rot[i]);
 }
 g_set_smallmap_kyoten(cl0buf->matrices,cl0buf->pos,cl0buf->rot,cl0buf->map,cl0buf->models,cl0buf->flags,cl0buf->tail,cl0buf->objects);
 cl0buf->state=0;
 for(i=0;i<2;++i){
  Packet *packet;
  Sprite *sprite;
  g_set_DefMenuEnv(cl0buf->env[i]);
  g_make_mode_moji_vifgt(cl0buf->mode[i]);
  g_make_moji_vifgt((u64 *)cl0buf->moji[i],1,505,48,stgclear_unit+8,6,81);
  packet=&cl0buf->packet[i];
  g_set_vifcode4(packet,sizeof(Packet));
  packet->gour_tag[0]=GR_TAG[0]+6;packet->gour_tag[1]=GR_TAG[1];
  g_init_briefing_stagename_back(packet->background);
  for(j=0;j<2;++j)MakePanel(&packet->gour[j],cl0_g_xy[j],xy,1);
  for(j=0;j<2;++j)MakePanel(&packet->gour[j+2],cl0_g_xy[j+2],xy,0);
  packet->tag[0]=SPTEX_TAG[0]+192;
  packet->tag[1]=(SPTEX_TAG[1]&~15ULL)|7;
  sprite=packet->sprites;
  {
   int next_side = 0;
   do {
    side = next_side++;
    for(j=0;j<12;++j){
     for(column=0;column<8;++column){
      g_init_SpriTex(sprite,cl0_star_xy[side].texture+80);
      g_ivector_SetInitData(xy,cl0_star_xy[side].xy,gResV_div);
      if(side==0){xy[0]+=column*8;xy[2]+=column*8;}
      else{xy[0]-=column*8;xy[2]-=column*8;}
      xy[1]+=j*24/gResV_div;
      xy[3]+=j*24/gResV_div;
      g_ivector_ADD_gScreen(xy);g_ivector_SLL_4(xy);
      g_set_SprtXYZ(sprite,xy,0xfff8);
      g_ivector_SetInitData(xy,cl0_star_xy[side].uv,1);g_ivector_SLL_4(xy);
      g_set_SprtUV(sprite,xy);
      sprite->color=0x100000000ULL;
      ++sprite;
     }
    }
   } while (next_side < 2);
  }
  g_init_briefing_back(cl0buf->back[i]);
 }
 g_set_briefing_stagename(&cl0buf->font);
 for(i=0;i<5;++i)g_set_font_moji3(&cl0buf->font,cl0_moji[i],cl0_mj_xy[i],0);
 for(i=0;i<2;++i){
  Font *font=&cl0buf->font;
  const char *name=g_stage_name(i,-1,-1,1);
  g_set_font_moji3(font,name,cl0_mj_xy[i+5],0);
 }
 cl0buf->time=maindata.frames/1800;
 g_IntMinMaxClip(&cl0buf->time,0,199);
 for(side=0;side<2;++side){
  int *leader=&cl0buf->leaders[side][11];
  for(j=11;j>=0;--j)*leader--=-1;
 }
 get_replaydata(0);set_leader_name(0);set_leader_name(1);
}
