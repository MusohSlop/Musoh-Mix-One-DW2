typedef struct HorseInfo {unsigned char unknown[0x1f0];void *rider;int active,field_1f8;short field_1fc,field_1fe;} HorseInfo;
extern HorseInfo gHorseInfoBack[64];
extern HorseInfo *gHorseInfoTop;
extern void init_motion_table(void *,int);
void PushHorseInfo(void){int n;HorseInfo *p;gHorseInfoTop=gHorseInfoBack;p=gHorseInfoTop;for(n=63;n>=0;n--,p++){init_motion_table(p,-1);p->rider=0;p->active=0;p->field_1f8=0;p->field_1fc=0;p->field_1fe=0;}}
