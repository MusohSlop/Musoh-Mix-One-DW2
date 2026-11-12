#include "043_miyalist.h"
void draw_List_control(int buffer)
{
 int count,i;
 {EvrobObj *o;for(o=TopOfEvrobObj;o;o=o->next)if(o->active==1&&o->draw)o->draw(o);}
 sceVif1PkRef(&gVif1Packet[buffer],WaitVU,3,0,0,0);
 sceVif1PkRef(&gVif1Packet[buffer],DtheRegOFF,3,0,0,0);
 sceVif1PkRef(&gVif1Packet[buffer],EndOfPacket,3,0,0,0);
 {Vu1PartObj *o;for(o=TopOfVu1PartObj;o;o=o->next)if(o->active==1&&o->draw)o->draw(o,buffer);}
 GetViewRot(&ViewRotForEffect);
 ee_unit_matrix(&ViewRotMatForEffLight);
 ee_vu0_rot_matrix_x(&ViewRotMatForEffLight,&ViewRotMatForEffLight,ViewRotForEffect.v[0]);
 ee_vu0_rot_matrix_y(&ViewRotMatForEffLight,&ViewRotMatForEffLight,ViewRotForEffect.v[1]);
 EndOfPacket[4]=gDither[buffer];
 sceVif1PkRef(&gVif1Packet[buffer],WaitVU,3,0,0,0);
 count=0;
 {Effect *o;int screen[4];
  for(o=TopOfEffectObj;o;o=o->next)if(o->active==1&&o->draw){
   sheetRotTransPers(screen,&GsWSMATRIX,&o->position);
   if(screen[2]>0){ZsortEffectObj[count++]=o;o->depth=(float)screen[2];}
  }
 }
 if(count>=2)Zsort(ZsortEffectObj,0,count-1);
 for(i=0;i<count;i++){ZsortEffectObj[i]->draw(ZsortEffectObj[i],buffer);ZsortEffectObj[i]=0;}
 {Effect *o;for(o=TopOfEffLightObj;o;o=o->next)if(o->active==1&&o->draw)o->draw(o,buffer);}
 {Effect *o;for(o=TopOfSheetObj;o;o=o->next)if(o->active==1&&o->draw)o->draw(o,buffer);}
 sceVif1PkRef(&gVif1Packet[buffer],EndOfPacket,3,0,0,0);
}
