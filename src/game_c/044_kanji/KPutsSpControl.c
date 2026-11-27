#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_SP_EN 0x52b1c
#define KC_SPRITES 1024
#else
#define KC_SP_EN 0x2cb9c
#define KC_SPRITES 544
#endif
typedef struct Anim{int active,mode,pad[8];}Anim;
typedef struct State{unsigned char pad[KC_SP_EN];unsigned int count;Anim anim[KC_SPRITES][2];}State;
extern State kc;
extern void KPutsSPControlMove(int),KPutsSPControlCaution(int),KPutsSPControlLoop(int),KPutsSPControlFade(int),KPutsSPControlMove2(int),KPutsSPControlExtFade(int),KPutsSPControlUpDown(int),KPutsSPControlLeftFade(int);
void KPutsSpControl(void){int i,j;for(i=0;i<KC_SPRITES&&i<kc.count;i++){for(j=0;j<2;j++){Anim*p=&kc.anim[i][j];if(p->active){switch(p->mode){case 0:break;case 1:case 2:KPutsSPControlMove(i);break;case 4:case 5:KPutsSPControlCaution(i);break;case 6:KPutsSPControlLoop(i);break;case 8:case 9:KPutsSPControlFade(i);break;case 10:KPutsSPControlMove2(i);break;case 11:case 12:KPutsSPControlExtFade(i);break;case 13:KPutsSPControlUpDown(i);break;case 14:KPutsSPControlLeftFade(i);break;}}}}}
#else
typedef struct Anim{int active,mode,pad[8];}Anim;
typedef struct State{unsigned char pad[0x176c4];unsigned int count;Anim anim[256][2];}State;
extern State kc;
extern void KPutsSPControlMove(int),KPutsSPControlCaution(int),KPutsSPControlLoop(int),KPutsSPControlFade(int),KPutsSPControlMove2(int),KPutsSPControlExtFade(int),KPutsSPControlUpDown(int),KPutsSPControlLeftFade(int);
void KPutsSpControl(void){int i,j;for(i=0;i<256&&i<kc.count;i++){for(j=0;j<2;j++){Anim*p=&kc.anim[i][j];if(p->active){switch(p->mode){case 0:break;case 1:case 2:KPutsSPControlMove(i);break;case 4:case 5:KPutsSPControlCaution(i);break;case 6:KPutsSPControlLoop(i);break;case 8:case 9:KPutsSPControlFade(i);break;case 10:KPutsSPControlMove2(i);break;case 11:case 12:KPutsSPControlExtFade(i);break;case 13:KPutsSPControlUpDown(i);break;case 14:KPutsSPControlLeftFade(i);break;}}}}}
#endif
