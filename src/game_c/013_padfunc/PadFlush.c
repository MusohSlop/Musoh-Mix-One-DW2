/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D221.c (wave 2, n5c). */
struct Data220{unsigned short held,pressed,repeated;unsigned char analogHeld,analogPressed,analogRepeated,analog[8],extra[4],pressure[12];};
struct Work220{unsigned pad[64];unsigned char digitalCount[16],digitalRepeat[16],analogCount[8],analogRepeat[8],data[3][32],latest[32];};
extern struct Data220 g_aPadData[2];
extern struct Work220 g_aPadWorkData[2];
extern int g_bSoftReset;
static __inline__ void clear_data220(struct Data220*d){
 int k;unsigned char *p,*pressure;
 d->held=0;d->pressed=0;d->repeated=0;d->analogHeld=0;d->analogPressed=0;d->analogRepeated=0;
 p=&d->analog[7];for(k=7;k>=0;k--)*p--=0;
 pressure=d->pressure;
 p=&d->extra[3];for(k=3;k>=0;k--)*p--=127;
 p=pressure+11;for(k=11;k>=0;k--)*p--=0;
}
static __inline__ void clear_work220(struct Work220*w){
 unsigned j;
 for(j=0;j<16;j++){w->digitalCount[j]=0;w->digitalRepeat[j]=0;}
 for(j=0;j<8;j++){w->analogCount[j]=0;w->analogRepeat[j]=0;}
 for(j=0;j<3;j++)w->data[j][0]=255;
 w->latest[0]=255;
}
void PadFlush(void){
 unsigned i;
 for(i=0;i<2;) {unsigned next=i+1; clear_data220(&g_aPadData[i]);i=next;}
 g_bSoftReset=0;
 for(i=0;i<2;i++)clear_work220(&g_aPadWorkData[i]);
 {int port,k;
  for(port=0;port<2;port++){
   struct Work220*w=&g_aPadWorkData[port];
   for(k=0;k<16;k++){w->digitalCount[k]=0;w->digitalRepeat[k]=0;}
   for(k=0;k<8;k++){w->analogCount[k]=0;w->analogRepeat[k]=0;}
  }
 }
}
