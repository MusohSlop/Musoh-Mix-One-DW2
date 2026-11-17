#include "044_kanji.h"
#include "230_libvifpk.h"
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {
 u128 q;
 struct {u64 nloop:15,eop:1,pad:30,pre:1,prim:11,flg:2,nreg:4;u64 reg0:4,regs:60;} b;
} GifTag;
typedef struct {unsigned int vif[4];GifTag tag;u64 value,reg;} RegisterPacket;
typedef struct {
 char env[160];RegisterPacket fixed_dither[2];char before_restore[0xb80-0x100];
 RegisterPacket restore_dither[2];char sprite_env[160];RegisterPacket mosaic[2],normal[2];
} PacketView;
typedef struct { u_long128 words[7]; } SeatBand;
extern sceVif1Packet gVif1Packet[2];
extern u64 gDither[2];
extern void KPutsPlconClear(unsigned),KPutsVifcodeSort(void),KPutsSeatControlFade(int),KPutsSeatControlCaution(int,int),KPutsSpControl(void);
static int mosaic_masks[16]={0,1,1,1,3,3,3,7,7,3,3,3,1,1,1,0};
static inline void InitRegister(RegisterPacket *p){
 p->vif[0]=0x11000000;p->vif[1]=0;p->vif[2]=0;p->vif[3]=0x50000002;
 p->tag.q=0;
 p->tag.b.nloop=1;p->tag.b.eop=1;p->tag.b.nreg=1;p->tag.b.reg0=14;
}
typedef struct {char prefix[0x17620];int seats_enabled;SpAnim seat_anim[4];char gap[0x1eec8-0x176c4];int mosaic;} ExtendedContext;
static inline int SeatsEnabled(void){return ((ExtendedContext*)&kc)->seats_enabled;}
static inline SpAnim *SeatControl(int i){return &((ExtendedContext*)&kc)->seat_anim[i];}
static inline int Mosaic(void){return ((ExtendedContext*)&kc)->mosaic;}
static inline RegisterPacket *FramePacket(RegisterPacket *base,int frame){return base+frame;}
void KPutsVifTrans(void){
 int frame=*(int*)0x70003ffc;
 PacketView *view=(PacketView*)&kc;
 sceVif1Packet *packet=&gVif1Packet[frame];
 RegisterPacket *restore=FramePacket(view->restore_dither,frame),*fixed=FramePacket(view->fixed_dither,frame),*normal=FramePacket(view->normal,frame),*mosaic=FramePacket(view->mosaic,frame);
 unsigned int id;
 int i,j,mode;
 for(id=0;id<256;id++){
  SpAnim *a=&kc.str_anim[id];
  if(kc.entry[id].active&&a->active&&a->mode==3&&id<256){
   if(a->counter>=a->time){KPutsPlconClear(id);a->active=0;}
   a->counter++;
  }
 }
 KPutsVifcodeSort();
 {
  SpAnim *animation = SeatControl(0);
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
 if(SeatsEnabled()){
  sceVif1PkRef(packet,(u_long128 *)&kc,10,0,0,0);
  InitRegister(fixed);fixed->value=0x2121121221211212ULL;fixed->reg=0x44;
  sceVif1PkRef(packet,(u_long128 *)fixed,3,0,0,0);
  for(i=0;i<4;i++)if(kc.seat[i].used==1){
   SeatBand *band = SeatspSelect(2, i);
   for (j = 0; j < 3; j++, band++)
    sceVif1PkRef(packet, band->words, 7, 0, 0, 0);
  }
  InitRegister(restore);restore->value=gDither[frame];restore->reg=0x44;
  sceVif1PkRef(packet,(u_long128 *)restore,3,0,0,0);
 }
 if(kc.sp_enabled){
  sceVif1PkRef(packet,(u_long128 *)view->sprite_env,10,0,0,0);
  mode=0;
  for(i=0;i<256;i++){
   if(kc.entry[i].active==1){
    if(Mosaic()){
     if(mode==0&&kc.entry[i].pad==1){
      int level=Mosaic()&15;
      InitRegister(mosaic);
      if(level){u64 mask=(unsigned int)(0x3ff-mosaic_masks[level]);mosaic->value=(mask<<4)|((mask<<24)|15);}
      else mosaic->value=5;
      mosaic->reg=9;mode=1;sceVif1PkRef(packet,(u_long128 *)mosaic,3,0,0,0);
     }else if(mode==1&&kc.entry[i].pad==0){
      InitRegister(normal);normal->reg=9;normal->value=5;
      mode=0;sceVif1PkRef(packet,(u_long128 *)normal,3,0,0,0);
     }
    }
    for(j=(int)kc.entry[i].start;j<=(int)kc.entry[i].end;j++)sceVif1PkRef(packet,(u_long128 *)KspbufSelect(2,j),9,0,0,0);
   }
  }
  sceVif1PkRef(packet,(u_long128 *)((char*)&kc+0x12d40),10,0,0,0);
 }
 for(id=(unsigned)kc.sub_table;id<kc.table_max;id++){
  unsigned *used=(unsigned*)((char*)&kc+0x15a90)+id;
  if(*used==2)*used=0;
 }
 kc.field_12e34=(kc.field_12e34+1)&0xffff;
}
