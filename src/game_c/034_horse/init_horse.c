#include "region.h"
/* HORSE_MAX as in include/034_horse.h (that header's HorseInfo clashes with this unit's own). */
#if DW2_REGION >= DW2_REGION_US
#define HORSE_MAX 48
#else
#define HORSE_MAX 64
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct HorseInfo { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char unknown[32]; void *dw2_p20[2]; void *dw2_p28[2]; void *dw2_p30[2]; void *dw2_p38; unsigned char dw2_unknown_3c[132]; void *dw2_pc0[3]; unsigned char dw2_dw2_unknown_38_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_unknown_38_d0[220]; void *dw2_p1ac; unsigned char dw2_dw2_unknown_38_1b0[28]; void *dw2_p1cc; unsigned char dw2_dw2_unknown_38_1d0[32];void *rider;int active,field_1f8;short field_1fc,field_1fe;} HorseInfo;
#else
typedef struct HorseInfo {unsigned char unknown[0x1f0];void *rider;int active,field_1f8;short field_1fc,field_1fe;} HorseInfo;
#endif
extern HorseInfo gHorseInfo[HORSE_MAX];
extern HorseInfo *gHorseInfoTop;
extern void init_motion_table(void *,int);
void init_horse(void){int n;HorseInfo *p;gHorseInfoTop=gHorseInfo;p=gHorseInfoTop;for(n=HORSE_MAX-1;n>=0;n--,p++){init_motion_table(p,-1);p->rider=0;p->active=0;p->field_1f8=0;p->field_1fc=0;p->field_1fe=0;}}
typedef struct HorseTextureFile {unsigned char unknown[16];} HorseTextureFile;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a model is 0x30 bytes on x86-64 (024_ddinit.h's Model) */
typedef struct HorseModel {unsigned long long texture;unsigned char unknown[__SIZEOF_POINTER__ == 8 ? 40 : 24];} HorseModel;
#else
typedef struct HorseModel {unsigned long long texture;unsigned char unknown[24];} HorseModel;
#endif
extern HorseTextureFile horse_tim[2];
extern HorseModel gModelHorse[2];
extern unsigned long long init_model_texture(void *,int,int);
void InitHorseTexture(void){int i,t=251;HorseModel *model=gModelHorse;HorseTextureFile *file=horse_tim;for(i=0;i<2;i++,t+=5,file++,model++){model->texture=init_model_texture(file,i+27,t);}}
