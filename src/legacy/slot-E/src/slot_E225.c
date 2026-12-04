typedef struct {char pad[48];float position[4];} Transform;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[128];Transform *matrices[2];char tail[0]; void *dw2_p88; char dw2_tail_8c[4];} Bone;
#else
typedef struct {char pad[128];Transform *matrices[2];char tail[8];} Bone;
#endif
typedef struct {char pad[12];Bone *bones;} Model;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float time;char pad[28]; void *dw2_p20; void *dw2_p24; void *dw2_p28; void *dw2_p2c; void *dw2_p30;Model *model;char pad1[0]; void *dw2_p38;short motion;char pad2[2]; char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad2_40[128]; void *dw2_pc0[3]; char dw2_dw2_pad2_40_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_pad2_40_d0[192];unsigned char active;} Frame;
#else
typedef struct {float time;char pad[48];Model *model;char pad1[4];short motion;char pad2[338];unsigned char active;} Frame;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the event robot (the battle unit at 0x10: its frame at 0x60, its reference position at 0x1b0) and
   the cont-list object with their list nodes' pointers named; the unit at 0x20 on x86-64 (include/dw2_listobj.h) */
typedef struct {char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_pad10[0x50];Frame frame;} Unit;
typedef struct {char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned short timer;} Effect;
#define DW2_EVROB_POSITION (__SIZEOF_POINTER__ == 8 ? 496 : 432)   /* (64-bit: the unit at 0x20, its frame at +0x50, the pivot at frame+0x180) */
#else
typedef struct {char pad[96];Frame frame;} Unit;
typedef struct {char pad[16];unsigned short timer;} Effect;
#endif
extern Unit *EvrobLiveID[50];extern int g_bEventNow;
extern int bInViewVolume(void*),fptosi(float);
extern void UnlinkList(Effect*),_SetEvSandSmoke0Sub(float*,unsigned short);
void SetEvSandSmoke0(Effect *effect,int buffer) {
 float position[4];int i,bone,key;Unit **cursor,*unit;Frame *frame;Model *model;float *source;
 effect->timer++;
 if(!g_bEventNow){UnlinkList(effect);return;}
 for(cursor=EvrobLiveID,i=0;i<50;cursor++,i++) {
  unit=*cursor;
  if(!unit)continue;
  frame=&unit->frame;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(!bInViewVolume((char*)unit+DW2_EVROB_POSITION))continue;
#else
  if(!bInViewVolume((char*)unit+432))continue;
#endif
  if(!frame->active)continue;
  model=frame->model;
  if(frame->motion!=5)continue;
  key=fptosi(frame->time);
  switch(key){case 1:bone=9;break;case 21:bone=8;break;default:continue;}
  source=model->bones[bone].matrices[buffer^1]->position;
  position[0]=source[0];position[1]=source[1];position[2]=source[2];position[3]=1;
  _SetEvSandSmoke0Sub(position,effect->timer);
 }
}
