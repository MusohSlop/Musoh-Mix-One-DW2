#include "ee_macros.h"
#include "region.h"
/* From sdk:slot-C/C302_check.json (SDK-assisted source, sdk_copy.h -> ee_macros.h). */
#if DW2_REGION >= DW2_REGION_EU
#define SV_RATE 0.18450184166431427f
#else
#define SV_RATE 0.1538461595773697f
#endif
typedef unsigned int u128 __attribute__((mode(TI)));
extern int ShiftOfView(u128*,u128*,float,float,float,float);
static __inline__ void CopyVector(u128 *out,u128 *in){sdk_copy16(out,in);}
int ShiftOfView_Target(u128 *position,u128 *target)
{
 u128 p,t;CopyVector(&p,position);CopyVector(&t,target);
 return ShiftOfView(&p,&t,-8.0f,-70.0f,450.0f,SV_RATE);
}
