#include "frame_parity.h"
#include "044_kanji.h"
#include "069_setprim.h"
#include "230_libvifpk.h"

typedef union {
 u_long128 q;
 struct {u64 nloop:15,eop:1,pad:30,pre:1,prim:11,flg:2,nreg:4;u64 reg0:4,regs:60;} b;
} GifTag;

typedef struct {
    unsigned int vif[4];
    GifTag tag;
    GsprmAD write;
} RegisterPacket;

typedef struct {
    unsigned int vif[4];
    u64 tag[2];
    GsprmAD writes[8];  /* setup tag sends eight A+D writes */
} EnvironmentPacket;

typedef struct {
    unsigned int vif[4];
    u64 tag[2], prim;
    GsprmGourVtx vertex[4];
    u64 pad;
} SeatBand;

typedef struct {
    unsigned int vif[4];
    u64 tag[2], tex0, prim;
    GsprmGourTexVtx vertex[4];
} GlyphPacket;

typedef struct {
    EnvironmentPacket seat_env;
    RegisterPacket fixed_dither[2];
    char before_restore[0xb80 - 0x100];
    RegisterPacket restore_dither[2];
    EnvironmentPacket sprite_env;
    RegisterPacket mosaic[2], normal[2];
#if DW2_REGION >= DW2_REGION_EU
    char before_final[0x48d40 - 0xd40];
#elif DW2_REGION >= DW2_REGION_US
    char before_final[0x27140 - 0xd40];
#else
    char before_final[0x12d40 - 0xd40];
#endif
    EnvironmentPacket final_env;
} PacketView;

#define PACKET_QWORDS(type) (sizeof(type) / sizeof(u_long128))

extern sceVif1Packet gVif1Packet[2];
extern u64 gDither[2];
extern void KPutsPlconClear(unsigned),KPutsVifcodeSort(void),KPutsSeatControlFade(int),KPutsSeatControlCaution(int,int),KPutsSpControl(void);
static int mosaic_masks[16]={0,1,1,1,3,3,3,7,7,3,3,3,1,1,1,0};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: no VIF quadword or GIF tag (kpc_reg records the packet's one A+D write by field) */
static inline void InitRegister(RegisterPacket *p){
 (void)p;
}
#else
static inline void InitRegister(RegisterPacket *p){
 p->vif[0]=0x11000000;p->vif[1]=0;p->vif[2]=0;p->vif[3]=0x50000002;
 p->tag.q=(u_long128){0};
 p->tag.b.nloop=1;p->tag.b.eop=1;p->tag.b.nreg=1;p->tag.b.reg0=14;
}
#endif
typedef struct {
    int active, mode;
    int from_alpha, to_alpha, clear_on_finish;
    int params[3];
    int time, counter;
} SeatAnimation;

#if DW2_REGION >= DW2_REGION_EU
/* Europe: the US layout with 1024 sprites (seat fades +0x25f80, mosaic +0x2f580). */
typedef struct {
    unsigned char prefix[0x52a78];
    unsigned int seat_count;
    SeatAnimation seat_anim[4];
    unsigned char before_mosaic[0x67f20 - 0x52b1c];
    int mosaic;
} ExtendedContext;
#elif DW2_REGION >= DW2_REGION_US
/* US: no glyph cell table (no first_cell/occupied/table_max). */
typedef struct {
    unsigned char prefix[0x2caf8];
    unsigned int seat_count;
    SeatAnimation seat_anim[4];
    unsigned char before_mosaic[0x389a0 - 0x2cb9c];
    int mosaic;
} ExtendedContext;
#else
typedef struct {
    unsigned char prefix[0x12e28];
    unsigned int first_cell;
    unsigned char before_occupancy[0x15a90 - 0x12e2c];
    unsigned int occupied[1764];  /* 42 x 42 atlas cells */
    unsigned int seat_count;
    SeatAnimation seat_anim[4];
    unsigned char before_mosaic[0x1eec8 - 0x176c4];
    int mosaic;
} ExtendedContext;
#endif

static inline int SeatsEnabled(void)
{
    return ((ExtendedContext *)&kc)->seat_count != 0;
}

static inline SeatAnimation *SeatControl(int i)
{
    return &((ExtendedContext *)&kc)->seat_anim[i];
}

static inline int Mosaic(void)
{
    return ((ExtendedContext *)&kc)->mosaic;
}

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the printer's packets as the renderer's draws, each in the order of its words (port/include/dw2_draw2d.h;
   docs/pc_port/native/layouts/kanji_text.md): an environment (eight state words), a register packet (one), a seat's
   band (KGR_TAG: PRIM, then RGBAQ and XYZ2 of four corners), a letter (VGT_TAG: TEX0_2, PRIM, then RGBAQ, UV and
   XYZ2 of four corners). Each is one reference of the PS2's frame, so each is its own recording. */
#include "dw2_setprim_rec.h"
static void kpc_env(sceVif1Packet *pk, EnvironmentPacket *e)
{
 d2_open(e, PACKET_QWORDS(EnvironmentPacket));
 d2_tag(0, 0);
 d2_ads(&e->writes[0].data, 8);
 d2_tag_end();
 d2_close(pk);
}
static void kpc_reg(sceVif1Packet *pk, RegisterPacket *r)
{
 d2_open(r, PACKET_QWORDS(RegisterPacket));
 d2_tag(0, 0);
 d2_ad((int)(r->write.addr & 0xff), r->write.data);
 d2_tag_end();
 d2_close(pk);
}
static void kpc_band(sceVif1Packet *pk, SeatBand *b)
{
 int k;
 d2_open(b, PACKET_QWORDS(SeatBand));
 d2_tag(0, 0);
 d2_word(0, b->prim);
 for (k = 0; k < 4; k++) {
  d2_word(1, b->vertex[k].rgbaq);
  d2_word(5, d2s_words(&b->vertex[k].xyz)[0]);
 }
 d2_tag_end();
 d2_close(pk);
}
static void kpc_glyph(sceVif1Packet *pk, void *g)
{
 d2_open(g, PACKET_QWORDS(GlyphPacket));
 d2_tag(0, 0);
 d2s_gourtex_words(&((GlyphPacket *)g)->tex0);
 d2_tag_end();
 d2_close(pk);
}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* a text that names a button, with the symbol of the player's own (port/include/dw2_prompts_draw.h); 0: none is in it */
#include "dw2_prompts_draw.h"
extern int dw2_pc_loop_wide;
static int kpc_prompts(sceVif1Packet *pk, EnvironmentPacket *env, int id)
{
 static dw2_prompt_glyph g[KC_SPRITES];
 dw2_prompt_line line = { pk, d2s_words(env->writes), 8, gResV_div, 0, dw2_prompts_centred[id], gScreenX, 0, 0, 0 };
 const SpAnim *run = &kc.sp_anim[kc.entry[id].start][0];
 int j, n = 0, at = 0;
 if (run->active && run->mode == 6 && run->time > 0) {      /* (KPutsSPControlLoop, which has moved it on since) */
  line.period = run->time;
  line.from = gScreenX - dw2_pc_loop_wide;
  line.span = 640 + 2 * dw2_pc_loop_wide;
  at = line.from - (run->counter - run->step + run->time) % run->time;
 }
 for (j = (int)kc.entry[id].start; j <= (int)kc.entry[id].end && n < KC_SPRITES; j++, n++) {
  GlyphPacket *p = (GlyphPacket *)KspbufSelect(2, j);
  g[n].name = p;
  g[n].w = d2s_words(&p->tex0);
  g[n].x = at + kc.sp_anim[j][0].from_x;
#if DW2_REGION >= DW2_REGION_US
  g[n].code = &dw2_prompts_cell[kc.sprite[j].pad[1] & 2047];
  g[n].n = 1;
#else
  g[n].code = &dw2_prompts_cell[kc.sprite[j].first & 2047];
  g[n].n = kc.sprite[j].last - kc.sprite[j].first + 1;
  if (g[n].n < 1 || g[n].n > 42) g[n].n = 1;
#endif
 }
 if (n && dw2_prompts_beside[id]) {
  const unsigned long long *a = g[0].w;
  dw2_prompts_beside_draw(&line, (const char *)g[0].name + 16, dw2_prompts_beside[id], (float)(a[4] & 0xffff) / 16,
                          (float)(a[4] >> 16 & 0xffff) / 16, (float)(a[10] >> 16 & 0xffff) / 16, (unsigned int)a[2]);
 }
 return dw2_prompts_text(&line, g, n);
}
#endif
static inline RegisterPacket *FramePacket(RegisterPacket *base,int frame){return base+frame;}
void KPutsVifTrans(void){
 int frame;
 PacketView *view;
 sceVif1Packet *packet;
 RegisterPacket *restore,*fixed,*normal,*mosaic;
 EnvironmentPacket *sprite;
 unsigned int id;
 EnvironmentPacket *final;
 int i,j,mode;
 frame=DW2_FRAME_PARITY;
 view=(PacketView*)&kc;
 packet=&gVif1Packet[frame];
 sprite=&view->sprite_env;
 fixed=FramePacket(view->fixed_dither,frame);
 restore=FramePacket(view->restore_dither,frame);
 mosaic=FramePacket(view->mosaic,frame);
 normal=FramePacket(view->normal,frame);
 final=&((PacketView *)&kc)->final_env;
 for(id=0;id<KC_ENTRIES;id++){
  if(kc.entry[id].active){
   SpAnim *a=&kc.str_anim[id];
   if(a->active&&a->mode==3&&id<KC_ENTRIES){
    if(a->counter>=a->time){KPutsPlconClear(id);a->active=0;}
    a->counter++;
   }
  }
 }
#if DW2_REGION < DW2_REGION_US
 KPutsVifcodeSort();
#endif
 {
  SeatAnimation *animation = SeatControl(0);
  int seat;
  for (seat = 0; seat < 4; seat++, animation++) {
   if (animation->active) {
    int mode = animation->mode;
    if (mode >= 0) {
     if (mode < 2)
      KPutsSeatControlFade(seat);
     else if (mode < 4)
      KPutsSeatControlCaution(seat, mode);
    }
   }
  }
 }
 KPutsSpControl();
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(SeatsEnabled()){
  kpc_env(packet,&view->seat_env);
  InitRegister(fixed);fixed->write.data=0x2121121221211212ULL;fixed->write.addr=0x44;
  kpc_reg(packet,fixed);
  for(i=0;i<4;i++)if(kc.seat[i].used==1){
   SeatBand *band = SeatspSelect(2, i);
   for (j = 0; j < 3; j++, band++)
    kpc_band(packet,band);
  }
  InitRegister(restore);restore->write.data=gDither[frame];restore->write.addr=0x44;
  kpc_reg(packet,restore);
 }
 if(kc.sp_enabled){
  kpc_env(packet,sprite);
  mode=0;
  for(i=0;i<KC_ENTRIES;i++){
   if(kc.entry[i].active==1){
    if(Mosaic()){
     if(mode==0&&kc.entry[i].pad==1){
      int level=Mosaic()&15;
      InitRegister(mosaic);
      if(level){u64 mask=(unsigned int)(0x3ff-mosaic_masks[level]);u64 high=(mask<<24)|15;mosaic->write.data=(mask<<4)|high;}
      else mosaic->write.data=5;
      mosaic->write.addr=9;kpc_reg(packet,mosaic);mode=1;
     }else if(mode==1&&kc.entry[i].pad==0){
      InitRegister(normal);normal->write.data=5;normal->write.addr=9;
      kpc_reg(packet,normal);mode=0;
     }
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if(dw2_prompts_on()&&kpc_prompts(packet,sprite,i))continue;
#endif
    for(j=(int)kc.entry[i].start;j<=(int)kc.entry[i].end;j++)kpc_glyph(packet,KspbufSelect(2,j));
   }
  }
  kpc_env(packet,final);
 }
#else
 if(SeatsEnabled()){
  sceVif1PkRef(packet,(u_long128 *)&view->seat_env,PACKET_QWORDS(EnvironmentPacket),0,0,0);
  InitRegister(fixed);fixed->write.data=0x2121121221211212ULL;fixed->write.addr=0x44;
  sceVif1PkRef(packet,(u_long128 *)fixed,PACKET_QWORDS(RegisterPacket),0,0,0);
  for(i=0;i<4;i++)if(kc.seat[i].used==1){
   SeatBand *band = SeatspSelect(2, i);
   for (j = 0; j < 3; j++, band++)
    sceVif1PkRef(packet, (u_long128 *)band, PACKET_QWORDS(SeatBand), 0, 0, 0);
  }
  InitRegister(restore);restore->write.data=gDither[frame];restore->write.addr=0x44;
  sceVif1PkRef(packet,(u_long128 *)restore,PACKET_QWORDS(RegisterPacket),0,0,0);
 }
 if(kc.sp_enabled){
  sceVif1PkRef(packet,(u_long128 *)sprite,PACKET_QWORDS(EnvironmentPacket),0,0,0);
  mode=0;
  for(i=0;i<KC_ENTRIES;i++){
   if(kc.entry[i].active==1){
    if(Mosaic()){
     if(mode==0&&kc.entry[i].pad==1){
      int level=Mosaic()&15;
      InitRegister(mosaic);
      if(level){u64 mask=(unsigned int)(0x3ff-mosaic_masks[level]);u64 high=(mask<<24)|15;mosaic->write.data=(mask<<4)|high;}
      else mosaic->write.data=5;
      mosaic->write.addr=9;sceVif1PkRef(packet,(u_long128 *)mosaic,PACKET_QWORDS(RegisterPacket),0,0,0);mode=1;
     }else if(mode==1&&kc.entry[i].pad==0){
      InitRegister(normal);normal->write.data=5;normal->write.addr=9;
      sceVif1PkRef(packet,(u_long128 *)normal,PACKET_QWORDS(RegisterPacket),0,0,0);mode=0;
     }
    }
    for(j=(int)kc.entry[i].start;j<=(int)kc.entry[i].end;j++)sceVif1PkRef(packet,(u_long128 *)KspbufSelect(2,j),PACKET_QWORDS(GlyphPacket),0,0,0);
   }
  }
  sceVif1PkRef(packet,(u_long128 *)final,PACKET_QWORDS(EnvironmentPacket),0,0,0);
 }
#endif
#if DW2_REGION < DW2_REGION_US
 {
 ExtendedContext *ext=(ExtendedContext *)&kc;
 unsigned int cell;
 for(cell=ext->first_cell;cell<((KanjiContext *)ext)->table_max;cell++){
  unsigned int *used=&ext->occupied[cell];
  if(*used==2)*used=0;
 }
 }
#endif
 kc.field_12e34=(kc.field_12e34+1)&0xffff;
}
