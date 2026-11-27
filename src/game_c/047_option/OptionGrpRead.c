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
typedef struct Motion87 {char pad[0x40];float position[4],rotation[4];char tail[0x190];} Motion87;
typedef struct Option87 {char pad[OC_OFS(0x36980)];Model87 model;Motion87 motion;char draw[0x21d8];int mode;} Option87;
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
  init_model_data(&ocp->model,model);
  ocp->model.texture=init_model_texture(texture,5,409);
  init_draw_model(ocp->draw,&ocp->model);
  ocp->motion.position[0]=0;
  ocp->motion.position[1]=0;
  ocp->motion.position[2]=0;
  ocp->motion.position[3]=1;
  ocp->motion.rotation[0]=0;
  ocp->motion.rotation[1]=0;
  ocp->motion.rotation[2]=0;
#if DW2_REGION >= DW2_REGION_EU
  ocp->mode=2;
  ocp->motion.rotation[3]=1;
#else
  ocp->motion.rotation[3]=1;
  ocp->mode=2;
#endif
  InitMotTbl(&ocp->motion);
  set_draw_model(ocp->draw,&ocp->model,&ocp->motion,0);
 }
}
