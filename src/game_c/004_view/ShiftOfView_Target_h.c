#include "ee_macros.h"
#include "region.h"
/* From sdk:slot-A/A404.check.json (SDK-assisted source, sdk_copy.h -> ee_macros.h). */
#if DW2_REGION >= DW2_REGION_EU
#define SV_RATE 0.18450184166431427f
#else
#define SV_RATE 0.1538461595773697f
#endif
typedef unsigned int Quad __attribute__((mode(TI)));
extern int ShiftOfView(Quad*,Quad*,float,float,float,float);
int ShiftOfView_Target_h(const Quad *position,const Quad *target){
 Quad p,t;sdk_copy16(&p,position);sdk_copy16(&t,target);
 return ShiftOfView(&p,&t,-15.5f,-250.0f,700.0f,SV_RATE);
}
