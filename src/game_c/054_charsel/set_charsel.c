#include "ee_macros.h"
#include "054_charsel.h"
#include "042_maindata.h"
typedef unsigned long long u64;
#define CB(off) ((char *)csel_buff + (off))
#define CI(off) (((struct{char p_[off];int v_;}*)csel_buff)->v_)
#define CF(off) (((struct{char p_[off];float v_;}*)csel_buff)->v_)
#define U64(p,off) (*(u64 *)((char *)(p) + (off)))
#define U16(p,off) (*(unsigned short *)((char *)(p) + (off)))
#define I16(p,off) (*(short *)((char *)(p) + (off)))
#define F32(p,off) (*(float *)((char *)(p) + (off)))
extern char *csel_buff;
extern unsigned char can_use_char[];
extern unsigned char g_csel_char_table[28][2];
extern short cs_init_data[];
extern int *gulClutData;
extern volatile int gScreenX;
extern char *chara_name[];
extern char D_003bc1c8[];
extern void g_ivector_SLL_4(int *),g_set_SprtUV(void *,int *),cs_set_rgb0(void *);
extern void ClearDispModel(void *),GetOriginalWeaponID(int,int *,int *),SetDispModelWeapon(void *,int,int),run_frame0(void *);
extern void g_all_clear_font_moji(void *),KWindowPutType(int),g_kWindowCol(int,int),g_set_font_moji(void *,char *,int,int,int,int,int);
extern char *g_stage_name(int,int,int,int);
extern void set_ps_cursor(void *,int);
#define BF(off) (*(float *)(buf + (off)))
static __inline__ void place_chars(char *buf,float count)
{
 int i,n;float a,s,c,r;char *m;
 n=0;m=buf+0x3a10;
 for(i=0;i<28;i++,m+=0x250){
  a=3.1415927f-(float)n*6.2831855f/count+BF(0x7a98);
  ee_vu0_sincos(a,&s,&c);
  r=BF(0x7ab0);
  F32(m,0x44)=a;F32(m,0x54)=0;F32(m,0x5c)=1.0f;F32(m,0x40)=0;
  F32(m,0x58)=r*c;F32(m,0x50)=r*s;F32(m,0x48)=0;F32(m,0x4c)=1.0f;
  if(can_use_char[g_csel_char_table[i][0]])n++;
 }
}
void set_charsel(void)
{
 int chara,wp,col,row,du,dv,n,a,k,i,stage,w0,w1,t;
 u64 c64;
 char *pk,*p0,*p1,*m;
 float target,d,f;
 chara=g_csel_char_table[CI(0x7aa4)][0];
 pk=CB(*(int *)0x70003ffc*0xd60+0x1d70);
 CI(0x7a80)=gstatus.record[chara].kills*21/400*6;
 U16(pk,0x250)=(unsigned short)(gScreenX+cs_init_data[0x48]+CI(0x7a80))<<4;
 CI(0x7a80)=gstatus.record[chara].level*21/255*6;
 U16(pk,0x290)=(unsigned short)(gScreenX+cs_init_data[0x51]+CI(0x7a80))<<4;
 CI(0x7a80)=gstatus.record[chara].b3*21/255*6;
 U16(pk,0x2d0)=(unsigned short)(gScreenX+cs_init_data[0x5a]+CI(0x7a80))<<4;
 U64(pk,0x320)=(U64(pk,0x320)&0xfff8001fffffffffULL)|(U64(gulClutData,(chara<<5)+0x1120)>>6<<37);
 row=chara/8;col=chara-row*8;
 du=(cs_init_data[0x72]-cs_init_data[0x70])*col;dv=(cs_init_data[0x73]-cs_init_data[0x71])*row;
 CI(0x7a80)=cs_init_data[0x70]+du;CI(0x7a84)=cs_init_data[0x71]+dv;CI(0x7a88)=cs_init_data[0x72]+du;CI(0x7a8c)=cs_init_data[0x73]+dv;
 g_ivector_SLL_4((int *)CB(0x7a80));
 g_set_SprtUV(pk+0x320,(int *)CB(0x7a80));
 wp=g_csel_char_table[CI(0x7aa4)][1];
 row=wp/4;col=wp-row*4;
 U64(pk,0x2e0)=(U64(pk,0x2e0)&0xfff8001fffffffffULL)|(U64(gulClutData,(wp<<5)+0x2620)>>6<<37);
 du=(cs_init_data[0x69]-cs_init_data[0x67])*col;dv=(cs_init_data[0x6a]-cs_init_data[0x68])*row;
 CI(0x7a80)=cs_init_data[0x67]+du;CI(0x7a84)=cs_init_data[0x68]+dv;CI(0x7a88)=cs_init_data[0x69]+du;CI(0x7a8c)=cs_init_data[0x6a]+dv;
 g_ivector_SLL_4((int *)CB(0x7a80));
 g_set_SprtUV(pk+0x2e0,(int *)CB(0x7a80));
 cs_set_rgb0(pk+0x6c0);
 if(CI(0x7a90)>0){
  n=--CI(0x7a90);
  if(n>=6)a=10-n;else a=n;
  t=a*192/5+64;
  c64=(u64)t|(u64)t<<8|(u64)t<<16|(u64)0x80<<24|(u64)1<<32;
  for(k=0;k<2;k++){
   p0=pk+0x4f0+k*0x70;p1=pk+0x5d0+k*0x70;
   if(CI(0x7aa8)==2){p0=pk+0x5d0+k*0x70;p1=pk+0x4f0+k*0x70;}
   U64(p0,0x58)=c64;U64(p0,0x40)=c64;U64(p0,0x28)=c64;U64(p0,0x10)=c64;
   U64(p1,0x58)=0x180404040ULL;U64(p1,0x40)=0x180404040ULL;U64(p1,0x28)=0x180404040ULL;U64(p1,0x10)=0x180404040ULL;
  }
  f=(float)CI(0x7a90);
  target=(float)CI(0x7aa0)*6.2831855f/(float)CI(0x7aac);
  d=CF(0x7a94)-target;
  if(d>3.1415927f)CF(0x7a98)=(d-6.2831855f)*f/10.0f+target;
  else if(d<=-3.1415927f)CF(0x7a98)=(d+6.2831855f)*f/10.0f+target;
  else CF(0x7a98)=d*f/10.0f+target;
  place_chars(csel_buff,(float)CI(0x7aac));
 }
 else{
  float cnt=(float)CI(0x7aac);
  CI(0x7aa8)=0;
  target=(float)CI(0x7aa0)*6.2831855f/cnt;
  CF(0x7a98)=target;CF(0x7a94)=target;
  place_chars(csel_buff,cnt);
  for(k=3,p0=pk+0x4f0;k>=0;k--,p0+=0x70){U64(p0,0x58)=0x180404040ULL;U64(p0,0x40)=0x180404040ULL;U64(p0,0x28)=0x180404040ULL;U64(p0,0x10)=0x180404040ULL;}
 }
 m=CB(0x39c0);
 for(i=0;i<28;i++,m+=0x250){
  if(can_use_char[g_csel_char_table[i][0]]){
   if(*(unsigned char *)(m+0x1e0)){if(F32(m,0xa8)-CF(0x28)>500.0f)ClearDispModel(*(void **)(m+0x84));}
   else if(F32(m,0xa8)-CF(0x28)<=500.0f){GetOriginalWeaponID(*(unsigned char *)(m+0x26),&w0,&w1);SetDispModelWeapon(m,w0,w1);}
  }
 }
 for(k=27,m=CB(0x39c0);k>=0;k--,m+=0x250)run_frame0(m+0x50);
 g_all_clear_font_moji(CB(0x3830));
 KWindowPutType(2);g_kWindowCol(15,15);
 g_set_font_moji(CB(0x3830),chara_name[chara],0xd0,0x16c,0x48,0x18,1);
 KWindowPutType(0);
 if(CI(0x7abc)==0){for(k=5,p0=pk+0xb80;k>=0;k--,p0+=0x50){U64(p0,0x38)=0x100000000ULL;U64(p0,0x28)=0x100000000ULL;U64(p0,0x18)=0x100000000ULL;U64(p0,0x8)=0x100000000ULL;}return;}
 KWindowPutType(2);g_kWindowCol(15,15);
 g_set_font_moji(CB(0x3830),D_003bc1c8,0x12a,0x122,0x2c,0x16,1);
 if(maindata.stage==6)stage=ssel_buff->current;else stage=maindata.scenario;
 if(chara==15&&CI(0x7ac0)==1)g_set_font_moji(CB(0x3830),g_stage_name(0,stage,16,0),0xc6,0x11e,0x60,0x1c,1);
 else g_set_font_moji(CB(0x3830),g_stage_name(0,stage,chara,0),0xc6,0x11e,0x60,0x1c,1);
 g_set_font_moji(CB(0x3830),g_stage_name(1,stage,chara,0),0x166,0x11e,0x60,0x1c,1);
 KWindowPutType(0);
 for(k=1,p0=pk+0xb80;k>=0;k--,p0+=0x50){U64(p0,0x8)=0x180600000ULL;U64(p0,0x18)=0x180600000ULL;U64(p0,0x28)=0x180300000ULL;U64(p0,0x38)=0x180300000ULL;}
 p0=pk+0xc20;
 for(k=2;k<6;k++,p0+=0x50){
  set_ps_cursor(p0,k);
  t=CI(0x7ab8)*16%448;
  if(t>223)t=479-t;else t+=32;
  c64=(u64)0x20|(u64)t<<8|(u64)t<<16|(u64)0x80<<24|(u64)1<<32;
  U64(p0,0x38)=c64;U64(p0,0x28)=c64;U64(p0,0x18)=c64;U64(p0,0x8)=c64;
 }
}
