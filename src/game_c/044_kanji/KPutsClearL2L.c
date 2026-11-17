#include "044_kanji.h"
void KPutsClearL2L(unsigned int handle)
{
 unsigned int id=handle,seat,i;
 int found=0;
 seat=id>>16;
 id&=0xffff;
 if(id<256 && kc.entry[id].active){
  found=1;
  for(i=kc.entry[id].start;i<=kc.entry[id].end;i++)
   KPutsSpAnimeSet(i,2,12,0,0,0,0,0,0);
  if(found && kc.entry[id].active){
   SpAnim *p=&kc.str_anim[id];
   p->active=1;p->mode=3;p->time=12;p->counter=0;
  }
 }
 if(seat<4 && kc.seat[seat].used){
  /* Four seat animations precede kc.sp_enabled; original base 0x41e494. */
  SpAnim *p=((SpAnim*)((char*)&kc+0x17624))+seat;
  p->from_x=48;p->from_y=1;p->time=12;p->counter=0;
  p->active=1;p->mode=1;p->to_x=0;
 }
}
