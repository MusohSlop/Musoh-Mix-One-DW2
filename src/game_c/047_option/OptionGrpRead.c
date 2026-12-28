#define OC_REGION_ONLY
#include "047_option.h"
#if DW2_REGION >= DW2_REGION_EU
#define OC_GRP_MODEL   16431   /* sector offsets of the option model and texture files */
#define OC_GRP_TEXTURE 16655
#else
#define OC_GRP_MODEL   18384
#define OC_GRP_TEXTURE 18608
#endif
typedef unsigned long long u64;
typedef struct Model87 {u64 texture;char pad[24];} Model87;
#ifdef OC_MODEL64
/* PC, 64-bit: the model, its motion and its drawing state are kept in oc_model64 (047_option.h), the motion's
   coordinate where the 64-bit GsMotion has it */
#include "009_gsfunc.h"
typedef struct Motion87 {char pad[OC_COORD64];float position[4],rotation[4];} Motion87;
typedef struct Option87 {char pad[OC_OFS(0x38d68)];int mode;} Option87;
unsigned char oc_model64[OC_MODEL64_BYTES] __attribute__((aligned(16)));
_Static_assert(__builtin_offsetof(GsMotion, coordinate) == OC_COORD64, "OC_COORD64");
_Static_assert(__builtin_offsetof(GsCoord, dirty) == OC_DIRTY64, "OC_DIRTY64");
_Static_assert(sizeof(GsMotion) <= 0x400 - 0x40, "the motion fits before the drawing state");
_Static_assert(0x400 + 0x2240 <= OC_MODEL64_BYTES, "the drawing state and its kind fit in the block");
#define OGR_MODEL  ((Model87 *)OC_MODEL64)
#define OGR_MOTION ((Motion87 *)OC_MOTION64)
#define OGR_DRAW   OC_DRAW64
#else
typedef struct Motion87 {char pad[0x40];float position[4],rotation[4];char tail[0x190];} Motion87;
typedef struct Option87 {char pad[OC_OFS(0x36980)];Model87 model;Motion87 motion;char draw[0x21d8];int mode;} Option87;
#define OGR_MODEL  (&ocp->model)
#define OGR_MOTION (&ocp->motion)
#define OGR_DRAW   (ocp->draw)
#endif
extern Option87 *ocp;
extern int OptionGrp[5],gGameMode;
extern u64 *gulTexData,bg1_tex0,bg2_tex0,bg3_tex0,bg4_tex0;
extern void *sec_read(int,int);
extern u64 load_tim_to_adr(void*,u64,int,int);
extern void free(void*),init_model_data(Model87*,int*),init_draw_model(void*,Model87*),InitMotTbl(Motion87*),set_draw_model(void*,Model87*,Motion87*,int);
extern u64 init_model_texture(int*,int,int);
static __inline__ void *ReadBackground(int sector,int count){bg2_tex0=0;bg3_tex0=0;return sec_read(sector,count);}
void OptionGrpRead(void)
{
 {void *data;
 data=sec_read(OptionGrp[3]+OC_SECTOR,OptionGrp[4]-OptionGrp[3]);
 bg1_tex0=load_tim_to_adr(data,gulTexData[24],410,0);
 free(data);}
 {void *data=ReadBackground(OptionGrp[1]+OC_SECTOR,OptionGrp[2]-OptionGrp[1]);
 bg4_tex0=load_tim_to_adr(data,gulTexData[16],408,0);
 free(data);}
 {
  int model[4]={OC_GRP_MODEL,224,0,0};
  int texture[4]={OC_GRP_TEXTURE,33,0,0};
  gGameMode=4;
  init_model_data(OGR_MODEL,model);
  OGR_MODEL->texture=init_model_texture(texture,5,409);
  init_draw_model(OGR_DRAW,OGR_MODEL);
  OGR_MOTION->position[0]=0;
  OGR_MOTION->position[1]=0;
  OGR_MOTION->position[2]=0;
  OGR_MOTION->position[3]=1;
  OGR_MOTION->rotation[0]=0;
  OGR_MOTION->rotation[1]=0;
  OGR_MOTION->rotation[2]=0;
#if DW2_REGION >= DW2_REGION_EU
  ocp->mode=2;
  OGR_MOTION->rotation[3]=1;
#else
  OGR_MOTION->rotation[3]=1;
  ocp->mode=2;
#endif
#ifdef OC_MODEL64
  OC_KIND64=ocp->mode;   /* the drawing state's kind, which in the 32-bit block is this word (047_option.h) */
#endif
  InitMotTbl(OGR_MOTION);
  set_draw_model(OGR_DRAW,OGR_MODEL,OGR_MOTION,0);
 }
}
