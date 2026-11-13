#include "ee_macros.h"
#include "054_charsel.h"
#include "042_maindata.h"
typedef unsigned long long u64;
#define U64(p,off) (*(u64 *)((char *)(p) + (off)))
#define U16(p,off) (*(unsigned short *)((char *)(p) + (off)))
#define I16(p,off) (*(short *)((char *)(p) + (off)))
#define F32(p,off) (*(float *)((char *)(p) + (off)))
extern CselBuff *csel_buff;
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
static __inline__ void place_chars(CselBuff *buf,float count)
{
 int i,n;float a,s,c,r;CselModel *m;
 n=0;m=&buf->obj[0].model;
 for(i=0;i<28;i++,m=(CselModel *)((char *)m+sizeof(CselObj))){
  a=3.1415927f-(float)n*6.2831855f/count+buf->target;
  ee_vu0_sincos(a,&s,&c);
  r=buf->radius;
  m->rot[1]=a;m->pos[1]=0;m->pos[3]=1.0f;m->rot[0]=0;
  m->pos[2]=r*c;m->pos[0]=r*s;m->rot[2]=0;m->rot[3]=1.0f;
  if(can_use_char[g_csel_char_table[i][0]])n++;
 }
}
void set_charsel(void)
{
 int chara,wp,col,row,du,dv,n,a,k,i,stage,w0,w1,t;
 u64 c64;
 char *pk,*p0,*p1;CselObj *o;
 float target,d,f;
 chara=g_csel_char_table[csel_buff->selected][0];
 pk=csel_buff->pkt[*(int *)0x70003ffc];
 csel_buff->vec[0]=gstatus.record[chara].kills*21/400*6;
 U16(pk,0x250)=(unsigned short)(gScreenX+cs_init_data[0x48]+csel_buff->vec[0])<<4;
 csel_buff->vec[0]=gstatus.record[chara].level*21/255*6;
 U16(pk,0x290)=(unsigned short)(gScreenX+cs_init_data[0x51]+csel_buff->vec[0])<<4;
 csel_buff->vec[0]=gstatus.record[chara].b3*21/255*6;
 U16(pk,0x2d0)=(unsigned short)(gScreenX+cs_init_data[0x5a]+csel_buff->vec[0])<<4;
 U64(pk,0x320)=(U64(pk,0x320)&0xfff8001fffffffffULL)|(U64(gulClutData,(chara<<5)+0x1120)>>6<<37);
 row=chara/8;col=chara-row*8;
 du=(cs_init_data[0x72]-cs_init_data[0x70])*col;dv=(cs_init_data[0x73]-cs_init_data[0x71])*row;
 csel_buff->vec[0]=cs_init_data[0x70]+du;csel_buff->vec[1]=cs_init_data[0x71]+dv;csel_buff->vec[2]=cs_init_data[0x72]+du;csel_buff->vec[3]=cs_init_data[0x73]+dv;
 g_ivector_SLL_4(csel_buff->vec);
 g_set_SprtUV(pk+0x320,csel_buff->vec);
 wp=g_csel_char_table[csel_buff->selected][1];
 row=wp/4;col=wp-row*4;
 U64(pk,0x2e0)=(U64(pk,0x2e0)&0xfff8001fffffffffULL)|(U64(gulClutData,(wp<<5)+0x2620)>>6<<37);
 du=(cs_init_data[0x69]-cs_init_data[0x67])*col;dv=(cs_init_data[0x6a]-cs_init_data[0x68])*row;
 csel_buff->vec[0]=cs_init_data[0x67]+du;csel_buff->vec[1]=cs_init_data[0x68]+dv;csel_buff->vec[2]=cs_init_data[0x69]+du;csel_buff->vec[3]=cs_init_data[0x6a]+dv;
 g_ivector_SLL_4(csel_buff->vec);
 g_set_SprtUV(pk+0x2e0,csel_buff->vec);
 cs_set_rgb0(pk+0x6c0);
 if(csel_buff->timer>0){
  n=--csel_buff->timer;
  if(n>=6)a=10-n;else a=n;
  t=a*192/5+64;
  c64=(u64)t|(u64)t<<8|(u64)t<<16|(u64)0x80<<24|(u64)1<<32;
  for(k=0;k<2;k++){
   p0=pk+0x4f0+k*0x70;p1=pk+0x5d0+k*0x70;
   if(csel_buff->direction==2){p0=pk+0x5d0+k*0x70;p1=pk+0x4f0+k*0x70;}
   U64(p0,0x58)=c64;U64(p0,0x40)=c64;U64(p0,0x28)=c64;U64(p0,0x10)=c64;
   U64(p1,0x58)=0x180404040ULL;U64(p1,0x40)=0x180404040ULL;U64(p1,0x28)=0x180404040ULL;U64(p1,0x10)=0x180404040ULL;
  }
  f=(float)csel_buff->timer;
  target=(float)csel_buff->slot*6.2831855f/(float)csel_buff->count;
  d=csel_buff->previous-target;
  if(d>3.1415927f)csel_buff->target=(d-6.2831855f)*f/10.0f+target;
  else if(d<=-3.1415927f)csel_buff->target=(d+6.2831855f)*f/10.0f+target;
  else csel_buff->target=d*f/10.0f+target;
  place_chars(csel_buff,(float)csel_buff->count);
 }
 else{
  float cnt=(float)csel_buff->count;
  csel_buff->direction=0;
  target=(float)csel_buff->slot*6.2831855f/cnt;
  csel_buff->target=target;csel_buff->previous=target;
  place_chars(csel_buff,cnt);
  for(k=3,p0=pk+0x4f0;k>=0;k--,p0+=0x70){U64(p0,0x58)=0x180404040ULL;U64(p0,0x40)=0x180404040ULL;U64(p0,0x28)=0x180404040ULL;U64(p0,0x10)=0x180404040ULL;}
 }
 for(i=0;i<28;i++){
  if(can_use_char[g_csel_char_table[i][0]]){
   o=&csel_buff->obj[i];
   if(o->model.shown){if(o->model.pos[2]-csel_buff->cam_z>500.0f)ClearDispModel(o->model.disp);}
   else if(o->model.pos[2]-csel_buff->cam_z<=500.0f){GetOriginalWeaponID(o->chara,&w0,&w1);SetDispModelWeapon(o,w0,w1);}
  }
 }
 for(k=27,o=csel_buff->obj;k>=0;k--,o++)run_frame0(&o->model);
 g_all_clear_font_moji(csel_buff->font);
 KWindowPutType(2);g_kWindowCol(15,15);
 g_set_font_moji(csel_buff->font,chara_name[chara],0xd0,0x16c,0x48,0x18,1);
 KWindowPutType(0);
 if(csel_buff->selecting_side==0){for(k=5,p0=pk+0xb80;k>=0;k--,p0+=0x50){U64(p0,0x38)=0x100000000ULL;U64(p0,0x28)=0x100000000ULL;U64(p0,0x18)=0x100000000ULL;U64(p0,0x8)=0x100000000ULL;}return;}
 KWindowPutType(2);g_kWindowCol(15,15);
 g_set_font_moji(csel_buff->font,D_003bc1c8,0x12a,0x122,0x2c,0x16,1);
 if(maindata.stage==6)stage=ssel_buff->current;else stage=maindata.scenario;
 if(chara==15&&csel_buff->side==1)g_set_font_moji(csel_buff->font,g_stage_name(0,stage,16,0),0xc6,0x11e,0x60,0x1c,1);
 else g_set_font_moji(csel_buff->font,g_stage_name(0,stage,chara,0),0xc6,0x11e,0x60,0x1c,1);
 g_set_font_moji(csel_buff->font,g_stage_name(1,stage,chara,0),0x166,0x11e,0x60,0x1c,1);
 KWindowPutType(0);
 for(k=1,p0=pk+0xb80;k>=0;k--,p0+=0x50){U64(p0,0x8)=0x180600000ULL;U64(p0,0x18)=0x180600000ULL;U64(p0,0x28)=0x180300000ULL;U64(p0,0x38)=0x180300000ULL;}
 p0=pk+0xc20;
 for(k=2;k<6;k++,p0+=0x50){
  set_ps_cursor(p0,k);
  t=csel_buff->frame*16%448;
  if(t>223)t=479-t;else t+=32;
  c64=(u64)0x20|(u64)t<<8|(u64)t<<16|(u64)0x80<<24|(u64)1<<32;
  U64(p0,0x38)=c64;U64(p0,0x28)=c64;U64(p0,0x18)=c64;U64(p0,0x8)=c64;
 }
}
