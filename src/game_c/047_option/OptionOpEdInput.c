#define OC_REGION_ONLY
#include "047_option.h"
/* The US build swaps the confirm and cancel buttons: 0x4000 confirms, 0x2000 cancels. */
#if DW2_REGION >= DW2_REGION_US
#define OPED_ON_8192  oped_trigger_c4096
#define OPED_ON_16384 oped_trigger_c8192
#else
#define OPED_ON_8192  oped_trigger_c8192
#define OPED_ON_16384 oped_trigger_c4096
#endif
typedef unsigned long long u64;
struct Option145 {unsigned char prefix[OC_OFS(0x38ea4 + OC_GROW)];unsigned int mode,group;int unused;unsigned int position;int character,timer;unsigned char gap[0x1c];u64 pressed,repeated;};
extern struct Option145*ocp;
extern struct {unsigned char prefix[0x1e34];int edit[24];}gstatus;
extern volatile u64 pad_tr,pad_rp;extern u64 opad[14];
extern int oe_scsel_max[12],oped_char2modelno[28];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void OSeMove(void),OSeMaru(void),OSeBatsu(void),od_edit_chk(void),scene_move(unsigned int),chrsel_move(unsigned int);   /* as defined */
#else
extern void OSeMove(void),OSeMaru(void),OSeBatsu(void),od_edit_chk(void),scene_move(u64),chrsel_move(u64);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int possel_move(int),OptionOpEdKaoChg(void),OptionEditPlayLoop(int);   /* as defined */
#else
extern int possel_move(u64),OptionOpEdKaoChg(void),OptionEditPlayLoop(int);
#endif
static __inline__ void UpdateCharacter(void){int i,model=gstatus.edit[ocp->position];for(i=0;i<28;i++)if(model==oped_char2modelno[i])break;if(i==28)i=0;ocp->character=i;}
int OptionOpEdInput(int frame){
 unsigned int i;u64 key,pressed=pad_tr;
 ocp->pressed=pressed;ocp->repeated=pad_rp;
 for(i=0;i<14;i++){
  key=ocp->pressed&opad[i];{u64 oped_trigger_value=key;if(oped_trigger_value==1024){goto oped_trigger_end;}if(oped_trigger_value<1025){if(oped_trigger_value==8){goto oped_trigger_c8;}goto oped_trigger_end;}if(oped_trigger_value==8192){goto OPED_ON_8192;}if(oped_trigger_value<8193){if(oped_trigger_value==2048){goto oped_trigger_end;}if(oped_trigger_value==4096){goto oped_trigger_c4096;}goto oped_trigger_end;}if(oped_trigger_value==16384){goto OPED_ON_16384;}goto oped_trigger_end;oped_trigger_c4096:{switch(ocp->mode){case 1:ocp->timer=28;ocp->mode=0;OSeBatsu();break;case 0:break;case 2:UpdateCharacter();ocp->timer=28;ocp->mode=1;OSeBatsu();break;}
   goto oped_trigger_end;}goto oped_trigger_end;oped_trigger_c8192:{if(ocp->group>=10)OptionEditPlayLoop(frame);
   else switch(ocp->mode){
    case 0:ocp->position=oe_scsel_max[ocp->group];UpdateCharacter();ocp->timer=28;ocp->mode=1;OSeMaru();break;
    case 1:UpdateCharacter();ocp->timer=28;ocp->mode=2;OSeMaru();break;
    case 2:if(OptionOpEdKaoChg()){if(ocp->group>=10)ocp->mode=0;else ocp->mode=1;ocp->timer=28;OSeMaru();}break;
   }goto oped_trigger_end;}goto oped_trigger_end;oped_trigger_c8:{OSeMaru();od_edit_chk();return 1;}goto oped_trigger_end;oped_trigger_end:;}
  key=ocp->repeated&opad[i];switch(key){
   case 0x10:case 0x20:case 0x40:case 0x80:
    switch(ocp->mode){case 0:scene_move(key);OSeMove();break;case 1:if(possel_move(key))OSeMove();break;case 2:chrsel_move(key);OSeMove();break;}
  }
 }
 return 0;
}
