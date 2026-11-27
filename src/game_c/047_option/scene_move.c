#define OC_REGION_ONLY
#include "047_option.h"
struct Option51 {unsigned char prefix[OC_OFS(0x38ea8 + OC_GROW)];unsigned int group,unused,position;int character;};
extern struct Option51 *ocp;
extern int oe_scsel_max[12],oped_char2modelno[28];
extern struct {unsigned char pad[0x1e34];int edit[24];} gstatus;
static __inline__ void update_character(void) {
 int i;
 if(ocp->position<24) {
  int model=gstatus.edit[ocp->position];
  for(i=0;i<28;i++) if(model==oped_char2modelno[i]) break;
  if(i==28)i=0;
  ocp->character=i;
 } else ocp->character=28;
}
void scene_move(unsigned int key) {
 switch(key) {
 case 0x10:
  switch(ocp->group) {
  case 0:ocp->group=5;break;
  case 6:ocp->group=10;break;
  default:ocp->group=ocp->group ? ocp->group-1 : 10;break;
  }break;
 case 0x40:
  switch(ocp->group) {
  case 5:ocp->group=0;break;
  case 10:ocp->group=6;break;
  default:ocp->group=(ocp->group+1)%11;break;
  }break;
 case 0x20: case 0x80:
  switch(ocp->group) {
  case 0:ocp->group=6;break;
  case 6:ocp->group=0;break;
  case 1:case 2:case 3:case 4:case 5:ocp->group=(ocp->group+5)%11;break;
  case 7:case 8:case 9:case 10:ocp->group=(ocp->group-5)%11;break;
  }break;
 }
 ocp->position=oe_scsel_max[ocp->group];
 update_character();
}
