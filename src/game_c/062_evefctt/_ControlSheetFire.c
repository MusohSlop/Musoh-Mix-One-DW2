#include "ee_macros.h"
#include "062_evefctt.h"

void _ControlSheetFire(Sheet *sheet,int index)
{
 Vector direction,position;
 Effect *effect;
 u64 texture;
 if(!g_bEventNow){UnlinkList(sheet);return;}
 if(!sheet->life){UnlinkList(sheet);return;}
 Setsheet_objST(sheet);
 ee_copy16(&sheet->position,_pfPos[index]);
 if(sheet->tick<sheet->delay)sheet->tick++;
 else{sheet->tick=0;sheet->frame=(u16)(sheet->frame+1)%sheet->frames;}
 if(sheet->age<4){sheet->scaleX+=0.30000001192092896f;sheet->scaleY+=0.4000000059604645f;}
 else if(sheet->age==10){sheet->scaleX=1.0f;sheet->scaleY=1.0f;}
 sheet->life--;
 sheet->age++;
 sheet->position.element[1]-=sheet->scaleY*30.0f;
 direction.element[0]=0.0f;direction.element[1]=0.0f;
 direction.element[2]=0.0f;direction.element[3]=1.0f;
 if(sheet->life%30==0){
  ee_copy16(&position,&sheet->position);
  position.element[0]+=(float)(rand()%20-10);
  position.element[1]+=(float)(rand()%10+10);
  texture=PART_YEL;
  effect=getList(3);
  if(!effect)return;
  set_vu1_part_obj(effect,&position,texture,16,2);
  effect->scale=1.0f;
  SetBlurLen(effect,0.20000000298023224f);
  effect->texcoords[0][0]=0.001953125f;
  effect->texcoords[0][1]=0.001953125f;
  effect->texcoords[0][2]=1.0f;
  effect->texcoords[0][3]=0.0f;
  effect->texcoords[1][0]=0.001953125f;
  effect->texcoords[1][1]=0.123046875f;
  effect->texcoords[1][2]=1.0f;
  effect->texcoords[1][3]=0.0f;
  effect->texcoords[2][0]=0.123046875f;
  effect->texcoords[2][1]=0.001953125f;
  effect->texcoords[2][2]=1.0f;
  effect->texcoords[2][3]=0.0f;
  effect->texcoords[3][0]=0.123046875f;
  effect->texcoords[3][1]=0.123046875f;
  effect->texcoords[3][2]=1.0f;
  effect->texcoords[3][3]=0.0f;
  effect->exec=_ControlPtclFireChipDown;
  effect->draw=draw_vu1_part;
  set_vu1_part_data(effect,&direction,1.100000023841858f,10.0f);
  effect->timer=60;
  effect->fade_time=rand()%22;
 }
}
