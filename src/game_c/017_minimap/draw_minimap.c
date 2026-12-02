#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define MM_Y0 1920.0f
#else
#define MM_Y0 1940.0f
#endif
#include "017_minimap.h"
/* FAKEMATCH: the original passes the step vector address fresh at each of the three group calls
   (addiu a1,sp,16 in every delay slot). Inlining a helper turns its step parameter into a constant
   equivalence, so each call loads a1 straight from sp+16 and cse keeps no shared pseudo. A void
   helper ends in a sibling call and cannot be inlined, so it returns an unused 0. */
static inline int set_minimap_groups(float *origin,float *step)
{
 set_minimap_group_map(origin,step);
 set_minimap_group_unit(origin,step);
 set_minimap_group_focus(origin,step);
 return 0;
}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the map's packets as the renderer's draws, each in the order of its words (port/include/dw2_draw2d.h;
   docs/pc_port/native/layouts/minimap.md). A marker (96 bytes: a VIF quadword, a GIF tag, then the words) is a
   sprite (SPTEX_TAG) or, for the player's arrow and group, a flat triangle (FL3_TAG). */
#include "dw2_setprim_rec.h"
static void mm_env(VifPacket *pk, unsigned char *e)
{
 d2_open(e, 10);
 d2_tag(0, 0);
 d2_ads((const d2_u64 *)(e + 32), 8);
 d2_tag_end();
 d2_close(pk);
}
/* n textured quads (GT_TAG, 14 words each) or triangles (GT3_TAG, 12 words) under one tag, after a 32-byte header */
static void mm_quads(VifPacket *pk, unsigned char *b, int qwc, int n, int tri)
{
 const d2_u64 *w = (const d2_u64 *)(b + 32);
 int i;
 d2_open(b, qwc);
 d2_tag(0, 0);
 for (i = 0; i < n; i++)
  if (tri)
   d2s_gourtex3_words(w + i * 12);
  else
   d2s_gourtex_words(w + i * 14);
 d2_tag_end();
 d2_close(pk);
}
static void mm_marker(VifPacket *pk, unsigned char *m, int flat)
{
 d2_open(m, 6);
 d2_tag(0, 0);
 if (flat)
  d2s_flat3_words((const d2_u64 *)(m + 32));
 else
  d2s_sprite_words((const d2_u64 *)(m + 32));
 d2_tag_end();
 d2_close(pk);
}
#endif
void draw_minimap(void)
{
 float origin[2],step[2];
 VifPacket *packet;
 GroupBuff *leader;UnitBuff *ub;
 int side,i,j,size;
 if(!mm_data.force&&(gGameMode&0x12)==2)return;
 if(mm_data.toggle||mm_data.enabled){
  float *data=mini_map_data[mm_data.size];
  origin[0]=data[2]+1728.0f;
  step[0]=data[0]*0.0625f;
  origin[1]=data[3]+MM_Y0;
  step[1]=data[1]*0.0625f;
  set_minimap_groups(origin,step);
  set_minimap_unit_compass(0.0f);
 }else set_minimap_unit();
 packet=&gVif1Packet[MM_BUFFER];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 mm_env(packet,m_a_env_on[MM_BUFFER]);
 if(mm_data.toggle||mm_data.enabled)mm_quads(packet,(unsigned char *)&map_buff[MM_BUFFER],1794,256,0);
 else{
  mm_quads(packet,map_u_buff[MM_BUFFER],194,32,1);
  mm_quads(packet,map_u_buff4[MM_BUFFER],226,32,0);
 }
 if(mm_data.toggle||mm_data.enabled){
  for(side=0;side<2;side++){
   leader=&group_buff[side][1];
   for(i=0;i<254;i++,leader++)if(leader->visible)mm_marker(packet,leader->packet+MM_BUFFER*96,0);
  }
  leader=group_buff[0];
  if(leader->visible)mm_marker(packet,leader->packet+MM_BUFFER*96,0);
  leader=group_buff[1];
  if(leader->visible)mm_marker(packet,leader->packet+MM_BUFFER*96,0);
  if(pgroup_buff.visible)
   for(i=0;i<2;i++)mm_marker(packet,&pgroup_buff.packet[i*96]+MM_BUFFER*192,1);
  for(i=0;i<2;i++)
   for(side=0;side<8;side++)
    for(j=0;j<3;j++)
     if(focus_buff[i][side][j].active)mm_marker(packet,focus_buff[i][side][j].packet+MM_BUFFER*96,0);
 }else{
  ub=unit_buff;
  for(i=0;i<324;i++){
   UnitBuff *b=&ub[i];
   MiniUnit *u=b->unit;
   if(u&&!u->dead&&!(field_wall_data[u->row*2+1][u->col*2+1]&4)&&b->visible)
    mm_marker(packet,b->packet+MM_BUFFER*96,0);
  }
  ub=player_buff_child;
  for(i=0;i<8;i++){
   UnitBuff *b=&ub[i];
   if(!b->unit->dead&&b->visible)mm_marker(packet,b->packet+MM_BUFFER*96,0);
  }
  if(!player_buff.unit->dead&&player_buff.visible)
   for(i=0;i<2;i++)mm_marker(packet,&player_buff.packet[i*96]+MM_BUFFER*192,1);
 }
 mm_quads(packet,(unsigned char *)&compass[MM_BUFFER],9,1,0);
#else
 sceVif1PkRef(packet,m_a_env_on[MM_BUFFER],10,0,0,0);
 if(mm_data.toggle||mm_data.enabled)sceVif1PkRef(packet,&map_buff[MM_BUFFER],1794,0,0,0);
 else{
  sceVif1PkRef(packet,map_u_buff[MM_BUFFER],194,0,0,0);
  sceVif1PkRef(packet,map_u_buff4[MM_BUFFER],226,0,0,0);
 }
 if(mm_data.toggle||mm_data.enabled){
  for(side=0;side<2;side++){
   leader=&group_buff[side][1];
   for(i=0;i<254;i++,leader++)if(leader->visible)sceVif1PkRef(packet,leader->packet+MM_BUFFER*96,6,0,0,0);
  }
  leader=group_buff[0];
  if(leader->visible)sceVif1PkRef(packet,leader->packet+MM_BUFFER*96,6,0,0,0);
  leader=group_buff[1];
  if(leader->visible)sceVif1PkRef(packet,leader->packet+MM_BUFFER*96,6,0,0,0);
  if(pgroup_buff.visible)
   for(size=6,i=0;i<2;i++){unsigned char *q=&pgroup_buff.packet[i*96];sceVif1PkRef(packet,q+MM_BUFFER*192,size,0,0,0);}
  for(i=0;i<2;i++)
   for(side=0;side<8;side++)
    for(j=0;j<3;j++)
     if(focus_buff[i][side][j].active)sceVif1PkRef(packet,focus_buff[i][side][j].packet+MM_BUFFER*96,6,0,0,0);
 }else{
  ub=unit_buff;
  for(i=0;i<324;i++){
   UnitBuff *b=&ub[i];
   MiniUnit *u=b->unit;
   if(u&&!u->dead&&!(field_wall_data[u->row*2+1][u->col*2+1]&4)&&b->visible)
    sceVif1PkRef(packet,b->packet+MM_BUFFER*96,6,0,0,0);
  }
  ub=player_buff_child;
  for(i=0;i<8;i++){
   UnitBuff *b=&ub[i];
   if(!b->unit->dead&&b->visible)sceVif1PkRef(packet,b->packet+MM_BUFFER*96,6,0,0,0);
  }
  if(!player_buff.unit->dead&&player_buff.visible)
   for(ub=(UnitBuff*)player_buff.packet,size=6,i=0;i<2;i++){unsigned char *q=&((unsigned char*)ub)[i*96];sceVif1PkRef(packet,q+MM_BUFFER*192,size,0,0,0);}
 }
 sceVif1PkRef(packet,&compass[MM_BUFFER],9,0,0,0);
#endif
}
