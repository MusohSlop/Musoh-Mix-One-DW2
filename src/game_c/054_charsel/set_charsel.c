#include "frame_parity.h"
#include "ee_macros.h"
#include "054_charsel.h"
#if DW2_REGION == DW2_REGION_FR
#define CS_NAME_W 0x150   /* FR: wider name line, "CONTRE", 14-dot stage names */
#define CS_VS_TEXT "CONTRE"
#define CS_VS_X 0x110
#define CS_VS_W 0x60
#define CS_ST_X0 0x26
#define CS_ST_X1 0x176
#define CS_ST_G 14
#elif DW2_REGION == DW2_REGION_DE
#define CS_NAME_W 0x160   /* DE: wider name line, "GEGEN", 14-dot stage names */
#define CS_VS_TEXT "GEGEN"
#define CS_VS_X 0x118
#define CS_VS_W 0x50
#define CS_ST_X0 0x2e
#define CS_ST_X1 0x16e
#define CS_ST_G 14
#else
#define CS_NAME_W 0xf0
#define CS_VS_TEXT "V.S."
#define CS_VS_X 0x120
#define CS_VS_W 0x40
#define CS_ST_X0 0x36
#define CS_ST_X1 0x166
#define CS_ST_G 16
#endif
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
extern void g_ivector_SLL_4(int *),g_set_SprtUV(void *,int *),cs_set_rgb0(u64 *);
extern void ClearDispModel(void *),GetOriginalWeaponID(int,int *,int *),run_frame0(void *);
struct DisplayWeapons;
struct WeaponUnit;
extern struct DisplayWeapons *SetDispModelWeapon(struct WeaponUnit *,int,int);
#if DW2_REGION >= DW2_REGION_US
extern int g_set_font_mojiF(void *,const char *,int,int,int,int,int,int,int,int);
#endif
extern void g_all_clear_font_moji(void *),KWindowPutType(int),g_kWindowCol(int,int);
extern int g_set_font_moji(void *,const char *,int,int,int,int,int);
extern char *g_stage_name(int,int,int,int);
extern void set_ps_cursor(void *,int);
typedef struct SelectionGouraud {
 u64 tag;
 struct { u64 rgba, xyz; } vertex[4];
 u64 tail;
} SelectionGouraud;

static inline void PaintSelection(SelectionGouraud *packet,u64 rgba)
{
 packet->vertex[3].rgba=rgba;
 packet->vertex[2].rgba=rgba;
 packet->vertex[1].rgba=rgba;
 packet->vertex[0].rgba=rgba;
}

#define PLACE_CHARS(B,C) {float count=(C); \
 o=(B)->obj;i=0;n=0; \
 for(;i<28;i++,o++){ \
  m=&o->model; \
  {float r; \
  target=3.1415927f-(float)n*6.2831855f/count+(B)->target; \
  ee_vu0_sincos_nomem(target,&s,&c); \
  r=(B)->radius; \
  m->rot[1]=target;m->pos[1]=0;m->pos[3]=1.0f;m->rot[0]=0; \
  m->pos[0]=r*s;m->pos[2]=r*c;m->rot[2]=0;m->rot[3]=1.0f; \
  } \
  if(can_use_char[g_csel_char_table[i][0]])n++; \
 } \
 }
#define PLACE_CHARS_IN(B,C) { \
 o=(B)->obj;i=0;n=0; \
 for(;i<28;i++,o++){ \
  m=&o->model; \
  {float r; \
  target=3.1415927f-(float)n*6.2831855f/(C)+(B)->target; \
  ee_vu0_sincos_nomem(target,&s,&c); \
  r=(B)->radius; \
  m->rot[1]=target;m->pos[1]=0;m->pos[3]=1.0f;m->rot[0]=0; \
  m->pos[0]=r*s;m->pos[2]=r*c;m->rot[2]=0;m->rot[3]=1.0f; \
  } \
  if(can_use_char[g_csel_char_table[i][0]])n++; \
 } \
 }
static inline float get_target(float d,float f,float target)
{
  if(d>3.1415927f)return (d-6.2831855f)*f/10.0f+target;
  else if(d<=-3.1415927f)return (d+6.2831855f)*f/10.0f+target;
  else return d*f/10.0f+target;
}
void set_charsel(void)
{
 int chara,dv,n,i,w0,w1,t;
 u64 c64;
 char *pk,*p0,*p1,*q0;
 CselObj *o;
 SelectionGouraud *side,*sd;
 float target,d,f,s,c;
 CselModel *m;
 pk=csel_buff->pkt[DW2_FRAME_PARITY];
 chara=g_csel_char_table[csel_buff->selected][0];
 csel_buff->vec[0]=gstatus.record[chara].kills*21/400*6;
 U16(pk,0x250)=(unsigned short)(gScreenX+cs_init_data[0x48]+csel_buff->vec[0])<<4;
 csel_buff->vec[0]=gstatus.record[chara].level*21/255*6;
 U16(pk,0x290)=(unsigned short)(gScreenX+cs_init_data[0x51]+csel_buff->vec[0])<<4;
 csel_buff->vec[0]=gstatus.record[chara].b3*21/255*6;
 U16(pk,0x2d0)=(unsigned short)(gScreenX+cs_init_data[0x5a]+csel_buff->vec[0])<<4;
 p0=pk+0x320;
 U64(p0,0)=(U64(p0,0)&0xfff8001fffffffffULL)|(U64(gulClutData,(chara<<5)+0x1120)>>6<<37);
 {int row,col;
 row=chara/8;
 col=chara-row*8;
 i=(cs_init_data[0x72]-cs_init_data[0x70])*col;
 dv=(cs_init_data[0x73]-cs_init_data[0x71])*row;
 csel_buff->vec[0]=cs_init_data[0x70]+i;
 csel_buff->vec[1]=cs_init_data[0x71]+dv;
 csel_buff->vec[2]=cs_init_data[0x72]+i;
 csel_buff->vec[3]=cs_init_data[0x73]+dv;}
 g_ivector_SLL_4(csel_buff->vec);
 g_set_SprtUV(p0,csel_buff->vec);
 {int row,col;
 i=g_csel_char_table[csel_buff->selected][1];
 p0=pk+0x2e0;
 U64(p0,0)=(U64(p0,0)&0xfff8001fffffffffULL)|(U64(gulClutData,(i<<5)+0x2620)>>6<<37);
 row=i/4;
 col=i-row*4;
 i=(cs_init_data[0x69]-cs_init_data[0x67])*col;
 dv=(cs_init_data[0x6a]-cs_init_data[0x68])*row;
 csel_buff->vec[0]=cs_init_data[0x67]+i;
 csel_buff->vec[1]=cs_init_data[0x68]+dv;
 csel_buff->vec[2]=cs_init_data[0x69]+i;
 csel_buff->vec[3]=cs_init_data[0x6a]+dv;}
 g_ivector_SLL_4(csel_buff->vec);
 g_set_SprtUV(p0,csel_buff->vec);
 cs_set_rgb0((u64 *)(pk+0x6c0));
 if(csel_buff->timer>0){
  csel_buff->timer--;
  if(csel_buff->timer>5)n=10-csel_buff->timer;else n=csel_buff->timer;
  t=n*192/5+64;
  for(i=0;i<2;i++){
   q0=pk+0x4f0+i*0x70;
   c64=(u64)t|(u64)t<<8|(u64)t<<16|(u64)0x80<<24|(u64)1<<32;
   p1=pk+0x5d0+i*0x70;
   if(csel_buff->direction==2){q0=pk+0x5d0+i*0x70;p1=pk+0x4f0+i*0x70;}
   U64(q0,0x58)=c64;U64(q0,0x40)=c64;U64(q0,0x28)=c64;U64(q0,0x10)=c64;
   U64(p1,0x58)=0x180404040ULL;U64(p1,0x40)=0x180404040ULL;U64(p1,0x28)=0x180404040ULL;U64(p1,0x10)=0x180404040ULL;
  }
  {CselBuff *b=csel_buff;target=(float)b->slot*6.2831855f/(float)b->count;b->target=(d=b->previous-target,f=b->timer,get_target(d,f,target));}
  PLACE_CHARS_IN(csel_buff,(float)csel_buff->count);
 }
 else{
  float cnt=(float)csel_buff->count;
  csel_buff->direction=0;
  csel_buff->previous=csel_buff->target=(float)csel_buff->slot*6.2831855f/cnt;
  PLACE_CHARS(csel_buff,cnt);
  for(i=0;i<4;i++){p1=pk+0x4f0+i*0x70;U64(p1,0x58)=0x180404040ULL;U64(p1,0x40)=0x180404040ULL;U64(p1,0x28)=0x180404040ULL;U64(p1,0x10)=0x180404040ULL;}
 }
 for(i=0,o=csel_buff->obj;i<28;i++,o++){
  CselModel *mm=&o->model;
  if(can_use_char[g_csel_char_table[i][0]]){
   if(mm->shown){if(mm->pos[2]-csel_buff->cam_z>500.0f)ClearDispModel(mm->disp);}
   else if(mm->pos[2]-csel_buff->cam_z<=500.0f){GetOriginalWeaponID(o->chara,&w0,&w1);SetDispModelWeapon((struct WeaponUnit *)o,w0,w1);}
  }
 }
 for(i=27,o=csel_buff->obj;i>=0;i--,o++)run_frame0(&o->model);
 g_all_clear_font_moji(csel_buff->font);
 CSEL_PUT_TYPE(2);g_kWindowCol(15,15);
#if DW2_REGION >= DW2_REGION_EU
 /* Europe: the name goes through g_set_font_mojiF (16 x 28 glyphs) and sits lower on the PAL screen. */
 g_set_font_mojiF(csel_buff->font,chara_name[chara],0xd4,0x19a,CS_NAME_W,0x1c,16,28,0,0);
#elif DW2_REGION >= DW2_REGION_US
 g_set_font_moji(csel_buff->font,chara_name[chara],0xd0,0x16c,0xf0,0x1c,0);
#else
 g_set_font_moji(csel_buff->font,chara_name[chara],0xd0,0x16c,0x48,0x18,1);
#endif
 CSEL_PUT_TYPE(0);
 if(csel_buff->selecting_side==0){
  for(i=0;i<6;i++)PaintSelection(((SelectionGouraud *)(pk+0xb80)+i),0x100000000ULL);
  return;
 }
 CSEL_PUT_TYPE(2);
#if DW2_REGION >= DW2_REGION_EU
 /* Europe: "V.S." in colour (15, 1), then (15, 15) again; the stage names 2 lines lower (0xf0). */
 g_kWindowCol(15,1);
 g_set_font_mojiF(csel_buff->font,CS_VS_TEXT,CS_VS_X,0xf2,CS_VS_W,0x18,16,24,1,0);
 g_kWindowCol(15,15);
 if(maindata.stage==CSEL_STAGE_FREE)i=ssel_buff->current;else i=maindata.scenario;
 if(chara==15&&csel_buff->side==1)g_set_font_mojiF(csel_buff->font,g_stage_name(0,i,16,0),CS_ST_X0,0xf0,0xe4,0x18,CS_ST_G,24,1,0);
 else g_set_font_mojiF(csel_buff->font,g_stage_name(0,i,chara,0),CS_ST_X0,0xf0,0xe4,0x18,CS_ST_G,24,1,0);
 g_set_font_mojiF(csel_buff->font,g_stage_name(1,i,chara,0),CS_ST_X1,0xf0,0xe4,0x18,CS_ST_G,24,1,0);
#elif DW2_REGION >= DW2_REGION_US
 g_kWindowCol(15,15);
 /* US: the VS line is drawn with g_set_font_mojiF and its 16 x 24 glyph size. */
 g_set_font_mojiF(csel_buff->font,"V.S.",0x120,0xf2,0x40,0x18,16,24,1,0);
 if(maindata.stage==CSEL_STAGE_FREE)i=ssel_buff->current;else i=maindata.scenario;
 if(chara==15&&csel_buff->side==1)g_set_font_mojiF(csel_buff->font,g_stage_name(0,i,16,0),0x36,0xee,0xe4,0x18,16,24,1,0);
 else g_set_font_mojiF(csel_buff->font,g_stage_name(0,i,chara,0),0x36,0xee,0xe4,0x18,16,24,1,0);
 g_set_font_mojiF(csel_buff->font,g_stage_name(1,i,chara,0),0x166,0xee,0xe4,0x18,16,24,1,0);
#else
 g_kWindowCol(15,15);
 g_set_font_moji(csel_buff->font,"VS",0x12a,0x122,0x2c,0x16,1);
 if(maindata.stage==CSEL_STAGE_FREE)i=ssel_buff->current;else i=maindata.scenario;
 if(chara==15&&csel_buff->side==1)g_set_font_moji(csel_buff->font,g_stage_name(0,i,16,0),0xc6,0x11e,0x60,0x1c,1);
 else g_set_font_moji(csel_buff->font,g_stage_name(0,i,chara,0),0xc6,0x11e,0x60,0x1c,1);
 g_set_font_moji(csel_buff->font,g_stage_name(1,i,chara,0),0x166,0x11e,0x60,0x1c,1);
#endif
 CSEL_PUT_TYPE(0);
 for(i=0;i<2;i++){
  sd=((SelectionGouraud *)(pk+0xb80)+i);
  sd->vertex[0].rgba=0x180600000ULL;
  sd->vertex[1].rgba=0x180600000ULL;
  sd->vertex[2].rgba=0x180300000ULL;
  sd->vertex[3].rgba=0x180300000ULL;
 }
 for(i=2;i<6;i++){
  side=((SelectionGouraud *)(pk+0xb80)+i);
  set_ps_cursor(side,i);
dv=csel_buff->frame*16%448;if(dv<=223)dv+=32;else dv=479-dv;PaintSelection(side,(u64)0x20|(u64)dv<<8|(u64)dv<<16|(u64)0x80<<24|(u64)1<<32);
 }
}
