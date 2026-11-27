#define OC_REGION_ONLY
#include "047_option.h"
struct Option50 {unsigned char prefix[OC_OFS(0x38ea8 + OC_GROW)];unsigned int group,unused,position;int character;};
extern struct Option50 *ocp;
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
int possel_move(int key) {
 switch(key) {
 case 0x80:
  if(ocp->position<=oe_scsel_max[ocp->group]) ocp->position=oe_scsel_max[ocp->group+1]-1;
  else ocp->position--;
  update_character();return 1;
 case 0x20:
  ocp->position++;
  if(ocp->position>=oe_scsel_max[ocp->group+1]) ocp->position=oe_scsel_max[ocp->group];
  update_character();return 1;
 }
 return 0;
}
