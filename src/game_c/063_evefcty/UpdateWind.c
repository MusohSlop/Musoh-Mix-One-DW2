
#include "063_evefcty.h"
extern EventEffect *_psSheetObj;
extern int _isEventDynamic,rand(void);
static inline int wind_active(void){return _psSheetObj->unused200;}
static inline float random_shift(float width){return (float)rand()*width*4.656612873077392578125e-10f;}
void UpdateWind(EventEffect *sheet) {
 EventVector drift={{0.0f,8.333333015441895f,-41.66666793823242f,0.0f}};
 if(g_bEventNow && !_isEventDynamic){sheet->alpha=0;return;}
 ee_vadd_xyzw(&sheet->position,&sheet->position,&drift);
 if(!wind_active())UnlinkList(sheet);
 sheet->alpha=(48*(int)_psSheetObj->fade_count)/300;
 if(sheet->position.v[2]-_psSheetObj->position.v[2]< -2500.0f){
  float random=random_shift(2000.0f);
  float z=sheet->position.v[2]-(-5000.0f);
  float slope=(z-60000.0f)/-5000.0f;
  sheet->position.v[2]=z;
  sheet->position.v[0]=random+51100.0f;
  sheet->position.v[1]=slope*1000.0f+(-1750.0f);
 }
 Setsheet_objST(sheet);
 if(!(rand()&3))sheet->frame++;
 if(sheet->frame>=sheet->end)sheet->frame=sheet->start;
}
