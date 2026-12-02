#include "frame_parity.h"
#include "region.h"
/* Text buffers: France 1440/1008, Germany 1728/1728, 1440/864 elsewhere (as in stgclear0_init). */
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
typedef unsigned long long u64;
struct Gour{u64 q[10];};struct Sprite{u64 q[8];};struct Packet{char vif[16];u64 tag[2];struct Sprite sprites[192];u64 grtag[2];char background[160];struct Gour gour[4];};
struct Clear0{char mode[2][STG0_MODE_N],moji[2][STG0_MOJI_N],env[2][144];struct Packet packet[2];char back[2][112],font[400],stage[64],matrix[64],clip[64],v0[16],v1[16],camera[16],rotation[16],matrices[54][64],pos[54][16],rot[54][16],objects[54][64];int map[54],state,field9d4c,field9d50,time;int unknown,counts[2];char pad0[96];int leaders[2][12],indices[2][12],ranks[2][12],unused[2][12],stars[2][12];char pad1[576];int power[2];char pad2[16];int flags[54],models[54];char tail[244];};
extern struct Clear0*cl0buf;extern int gResV_div,maindata[];extern short cl0_mj_xy[][6],cl0_g_xy[][4],cl0_star_xy[][9];extern char stgclear_unit[];extern const char*cl0_moji[];extern u64 GR_TAG[2],SPTEX_TAG[2];
extern void*memalign(unsigned,unsigned);extern void FlushCache(int),g_init_font_moji(void*),setup_View(void),SetView(void),make_stage_clip_matrix(void),g_init_briefing_stage(void*,void*,void*,void*,void*,int),g_init_briefing_camera(void*,void*),g_rot_briefing_stage(void*,void*),g_init_MatRotPos(void*,void*,void*),g_set_smallmap_kyoten(void*,void*,void*,void*,void*,void*,void*,void*),g_set_DefMenuEnv(void*),g_make_mode_moji_vifgt(void*),g_make_moji_vifgt(void*,int,int,int,void*,int,int),g_set_vifcode4(void*,int),g_init_briefing_stagename_back(void*),init_gour(void*,int),g_ivector_SetInitData(int*,void*,int),g_ivector_ADD_gScreen(int*),g_ivector_SLL_4(int*),g_set_GourXYZ(void*,int*,unsigned),g_init_SpriTex(void*,int),g_set_SprtXYZ(void*,int*,unsigned),g_set_SprtUV(void*,int*),g_init_briefing_back(void*),g_set_briefing_stagename(void*),g_IntMinMaxClip(int*,int,int),get_replaydata(int),set_leader_name(int);
extern int g_set_font_moji3(void*,const char*,const short*,int);extern const char*g_stage_name(int,int,int,int);
extern int gGameMode;extern u64 pad_data;extern const char*stgclear_explain[];extern void set_complement_pos(int),set_complement_rot(int),g_set_briefing_back(void*);
extern int g_kPutsLoop(const char*);
void stgclear0_set(int run){int xy[4],i,j,k,total,boundary;struct Packet*p=&cl0buf->packet[DW2_FRAME_PARITY];struct Sprite*s;struct Gour*g,*gp;
switch(cl0buf->state){
case 0:cl0buf->field9d50=0;cl0buf->field9d4c=0;cl0buf->state++;break;
case 1:if(run)cl0buf->field9d4c++;if(cl0buf->field9d4c>=90)cl0buf->state++;else set_complement_pos(cl0buf->field9d4c);break;
case 2:cl0buf->field9d4c=0;cl0buf->field9d50++;if(cl0buf->field9d50>cl0buf->time)cl0buf->state=10;else{get_replaydata(cl0buf->field9d50);cl0buf->state++;}
case 3:if(run){if(cl0buf->field9d4c==0)set_leader_name(0);else if(cl0buf->field9d4c==1)set_leader_name(1);cl0buf->field9d4c++;}if(cl0buf->field9d4c>=30){cl0buf->field9d4c=0;cl0buf->state=1;}else set_complement_rot(cl0buf->field9d4c);break;
case 10:j=1;if(gGameMode&64)j=2;g_kPutsLoop(stgclear_explain[j]);cl0buf->state++;break;
case 11:if(pad_data&0x1000){get_replaydata(0);set_leader_name(0);set_leader_name(1);g_set_smallmap_kyoten(cl0buf->matrices,cl0buf->pos,cl0buf->rot,cl0buf->map,cl0buf->models,cl0buf->flags,cl0buf->tail,cl0buf->objects);g_kPutsLoop(stgclear_explain[0]);cl0buf->state=0;}break;}
g_rot_briefing_stage(cl0buf->camera,cl0buf->rotation);
gp=&p->gour[2];for(i=0;i<2;i++)for(j=0;j<cl0buf->counts[i];j++){s=&p->sprites[i*96+j*8];for(k=0;k<8;k++){s->q[2]=0x100000000ULL;s++;}if(cl0buf->indices[i][j]>=0){s=&p->sprites[i*96+cl0buf->indices[i][j]*8];if(cl0buf->ranks[i][j]>=4){for(k=0;k<cl0buf->stars[i][j];k++){s->q[2]=0x180808080ULL;s++;}for(;k<8;k++){s->q[2]=0x100000000ULL;s++;}}}}
k=cl0buf->power[0]+cl0buf->power[1];if(k==0)k=1;k=cl0_g_xy[2][2]+cl0buf->power[0]*176/k;
g=gp;for(j=0;j<2;j++){g_ivector_SetInitData(xy,cl0_g_xy[j+2],gResV_div);xy[0]=k;g_ivector_ADD_gScreen(xy);g_ivector_SLL_4(xy);g_set_GourXYZ(g,xy,0xfff8);switch(j){case 0:g->q[1]=0x180ffff00ULL;g->q[3]=0x180ff0000ULL;break;case 1:g->q[1]=0x180ff00ffULL;g->q[3]=0x1800000ffULL;break;}g->q[5]=g->q[1];g->q[7]=g->q[3];g++;}
g_set_briefing_back(cl0buf->back[DW2_FRAME_PARITY]);}
