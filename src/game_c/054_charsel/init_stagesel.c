#include "054_charsel.h"
typedef unsigned long long u64;
#define U64(p,off) (*(u64 *)((char *)(p) + (off)))
#define I32(p,off) (*(int *)((char *)(p) + (off)))
#define U16(p,off) (*(unsigned short *)((char *)(p) + (off)))
typedef struct GlyphPacket { u64 words[18]; } GlyphPacket;
typedef struct MenuPacket {
 unsigned command, address, pad, vif;
 u64 tag[2], registers[14];
} MenuPacket;
typedef struct StageSelectWork {
 MenuPacket environment[2];
 char packet[2][0xa10];
 GlyphPacket title[2][5], subtitle[2][6], mode[2][10];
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
extern void g_set_vifcode4(void *,int),init_spritex(void *,u64,int),g_ivector_SetInitData(int *,short *,int),g_ivector_SLL_4(int *);
extern void g_set_SprtXYZ(void *,int *,int),g_set_SprtUV(void *,int *),init_gour(void *,int),ss_set_waku_def(int *);
extern void g_set_GourXYZ(void *,int *,int),g_init_SpriTex(void *,int),ss_set_stname_marker_def(int *,int);
extern void g_init_GourTex(void *,int),g_set_GourtXYZ(void *,int *,int),g_set_GourtUV(void *,int *);
extern void g_SelLR_init(void *,void *,short *,int,int),g_init_font_moji(void *);
void init_stagesel(void)
{
 u64 fog[3];
 int iv[4];
 int pt[4];
 u64 tim_a,tim_b;
 void *file;
 int i,j,k,f;
 char *pk,*p;
 short *d;
 int *phase;
 u64 *fg;
 ssel_buff=memalign(16,0x2ee0);
 FlushCache(0);
 stage_work->frame=30;
 file=sec_read(0xeb4a,0x61);FlushCache(0);tim_a=load_tim(file,0,0,0x22,0x105,0);free(file);
 file=sec_read(0xeb41,9);FlushCache(0);tim_b=load_tim(file,0,0,0x2b,0x129,0);free(file);
 for(i=0;i<8;i++){
  file=sec_read(ststill_file_sec[i].sector,ststill_file_sec[i].size);FlushCache(0);
  stage_work->texture[i]=load_tim(file,0,0,i+0x23,i+0x106,0);free(file);
  if(check_can_play_stage(i))can_use_stage[i]=1;else can_use_stage[i]=0;
 }
 for(i=0;i<3;i++){
  file=sec_read(stfog_file_sec[i].sector,stfog_file_sec[i].size);FlushCache(0);
  fog[i]=load_tim(file,(i<<7)&0x80,(i<<6)&0x80,0x2c,i+0x12a,0);free(file);
 }
 stage_work->timer=0;
 stage_work->current=0;
 for(f=0;f<2;f++){
  FlushCache(0);
  g_set_DefMenuEnv(&stage_work->environment[f]);
  g_make_moji_vifgt(stage_work->title[f][0].words,2,0x10,0x14,"STAGE",5,0x51);
  g_make_moji_vifgt(stage_work->subtitle[f][0].words,2,0x80,0x38,"SELECT",6,0x51);
  g_make_mode_moji_vifgt(stage_work->mode[f][0].words);
  pk=stage_work->packet[f];
  g_set_vifcode4(pk,0xa10);
  U64(pk,0x10)=SPTEX_TAG[0]+1;U64(pk,0x18)=(SPTEX_TAG[1]&~0xfULL)|7;
  p=pk+0x20;
  init_spritex(p,tim_a,1);
  g_ivector_SetInitData(iv,ss_init_data,gResV_div);g_ivector_ADD_gScreen(iv);g_ivector_SLL_4(iv);
  g_set_SprtXYZ(p,iv,0xfff0);
  g_ivector_SetInitData(iv,ss_init_data+4,1);g_ivector_SLL_4(iv);
  g_set_SprtUV(p,iv);
  U64(p,0x10)=0x180b0b0b0ULL;
  U64(pk,0x60)=GR_TAG[0]+1;U64(pk,0x68)=GR_TAG[1];
  p=pk+0x70;
  init_gour(p,1);
  ss_set_waku_def(iv);g_ivector_SLL_4(iv);
  g_set_GourXYZ(p,iv,0xfff8);
  U64(p,0x38)=0x14080ffffULL;U64(p,0x28)=0x14080ffffULL;U64(p,0x18)=0x14080ffffULL;U64(p,0x8)=0x14080ffffULL;
  U64(pk,0xc0)=SPTEX_TAG[0]+11;U64(pk,0xc8)=(SPTEX_TAG[1]&~0xfULL)|7;
  p=pk+0xd0;
  for(j=1;j<12;j++,p+=0x40){
   d=ss_init_data+j*9;
   if(j==9)init_spritex(p,tim_b,1);
   else if(j==11)init_spritex(p,stage_work->texture[stage_work->current],1);
   else g_init_SpriTex(p,d[8]+0x50);
   U64(p,0x10)=0x180808080ULL;
   if((unsigned)(j-9)<2)ss_set_stname_marker_def(iv,j);
   else{g_ivector_SetInitData(iv,d,gResV_div);g_ivector_ADD_gScreen(iv);}
   g_ivector_SLL_4(iv);
   g_set_SprtXYZ(p,iv,0xfff8);
   g_ivector_SetInitData(iv,ss_init_data+4+j*9,1);g_ivector_SLL_4(iv);
   g_set_SprtUV(p,iv);
   if((unsigned)(j-1)<8){
    if(can_use_stage[j-1])U64(p,0x10)=0x180606060ULL;
    else U64(p,0x10)=0x100303030ULL;
   }
  }
  U64(pk,0x390)=GT_TAG[0]+4;U64(pk,0x398)=(GT_TAG[1]&~0xfULL)|7;
  p=pk+0x3a0;d=ss_init_data+12*9+8;
  for(k=3;k>=0;k--,p+=0x70,d+=9){
   g_init_GourTex(p,d[0]+0x50);
   g_ivector_SetInitData(iv,d-8,gResV_div);g_ivector_ADD_gScreen(iv);g_ivector_SLL_4(iv);
   g_set_GourtXYZ(p,iv,0xfff8);
   g_ivector_SetInitData(iv,d-4,1);g_ivector_SLL_4(iv);
   g_set_GourtUV(p,iv);
   U64(p,0x58)=0x180404040ULL;U64(p,0x40)=0x180404040ULL;U64(p,0x28)=0x180404040ULL;U64(p,0x10)=0x180404040ULL;
  }
  U64(pk,0x560)=FL3_TAG[0]+1;U64(pk,0x570)=0x34b;U64(pk,0x568)=FL3_TAG[1];
  p=pk+0x570;
  U64(p,0x8)=0x18080ffffULL;U64(p,0x18)=0x14080ffffULL;U64(p,0x28)=0x14080ffffULL;
  pt[0]=stage_point_data[stage_work->current][0];
  pt[1]=stage_point_data[stage_work->current][1]/gResV_div;
  pt[2]=ss_init_data[0x63]-8;
  pt[3]=(ss_init_data[0x64]-8)/gResV_div;
  g_ivector_ADD_gScreen(pt);g_ivector_SLL_4(pt);
  U16(p,0x10)=pt[0];I32(p,0x14)=0xfff8;U16(p,0x12)=pt[1];
  U16(p,0x20)=pt[2];I32(p,0x24)=0xfff8;U16(p,0x22)=pt[3];
  U16(p,0x30)=pt[2]+0x180;
  U64(pk,0x5b0)=SPTEX_TAG[0]+12;
  U16(p,0x32)=pt[3];I32(p,0x34)=0xfff8;
  U64(pk,0x5b8)=(SPTEX_TAG[1]&~0xfULL)|7;
  p=pk+0x5c0;
  phase = stage_work->fog_phase;
  fg = fog;
  for (i = 0; i < 3; i++) {
   int *alpha = &phase[i];
   *alpha=(2-i)*43+1;
   for (k = 0; k < 4; k++, p += 0x40) {
    init_spritex(p,fg[i],1);
    U64(p,0)=(U64(p,0)&0xfff8001fffffffffULL)|(*(u64 *)((char *)gulClutData+0x2560)>>6<<37);
    g_ivector_SetInitData(pt,ss_init_fogdata0[k],gResV_div);g_ivector_ADD_gScreen(pt);g_ivector_SLL_4(pt);
    g_set_SprtXYZ(p,pt,0xfff4);
    g_ivector_SetInitData(pt,ss_init_fogdata1[i],1);g_ivector_SLL_4(pt);
    g_set_SprtUV(p,pt);
    U64(p,0x10)=((u64)(*alpha&0x3f)<<24)|0x100707070ULL;
   }
  }
  g_SelLR_init(pk+0x8c0,pk+0x8d0,ss_init_data+0x6c,4,0xffff);
 }
 g_init_font_moji(stage_work->font);
}
