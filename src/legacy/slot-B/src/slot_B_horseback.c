#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the horse (a frame) at its x86-64 offsets, as PushHorseInfo.c has it */
typedef struct HorseInfo { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char unknown[32]; void *dw2_p20[2]; void *dw2_p28[2]; void *dw2_p30[2]; void *dw2_p38; unsigned char dw2_unknown_3c[132]; void *dw2_pc0[3]; unsigned char dw2_dw2_unknown_38_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_unknown_38_d0[220]; void *dw2_p1ac; unsigned char dw2_dw2_unknown_38_1b0[28]; void *dw2_p1cc; unsigned char dw2_dw2_unknown_38_1d0[32];void *rider;int active,field_1f8;short field_1fc,field_1fe;} HorseInfo;
#else
typedef struct HorseInfo {unsigned char unknown[0x1f0];void *rider;int active,field_1f8;short field_1fc,field_1fe;} HorseInfo;
#endif
extern HorseInfo gHorseInfoBack[64];
extern HorseInfo *gHorseInfoTop;
extern void init_motion_table(void *,int);
void PushHorseInfo(void){int n;HorseInfo *p;gHorseInfoTop=gHorseInfoBack;p=gHorseInfoTop;for(n=63;n>=0;n--,p++){init_motion_table(p,-1);p->rider=0;p->active=0;p->field_1f8=0;p->field_1fc=0;p->field_1fe=0;}}
