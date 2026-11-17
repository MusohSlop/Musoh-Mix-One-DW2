/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D221.c (wave 2, n5c). */
struct Data220{unsigned short held,pressed,repeated;unsigned char analogHeld,analogPressed,analogRepeated,analog[8],extra[4],pressure[12];};
struct PadSample220 {
    unsigned char error, mode;
    unsigned short buttons;
    unsigned char analog[4], pressure[12], pad[12];
};
struct Work220 {
    unsigned int pad[64];
    unsigned char digitalCount[16], digitalRepeat[16], analogCount[8], analogRepeat[8];
    struct PadSample220 data[3], latest;
};
extern struct Data220 g_aPadData[2];
extern struct Work220 g_aPadWorkData[2];
extern int g_bSoftReset;
static __inline__ void clear_work220(struct Work220*w){
 unsigned j;
 for(j=0;j<16;j++){w->digitalCount[j]=0;w->digitalRepeat[j]=0;}
 for(j=0;j<8;j++){w->analogCount[j]=0;w->analogRepeat[j]=0;}
 for (j = 0; j < 3; j++)
  w->data[j].error = 255;
 w->latest.error=255;
}
void PadFlush(void){
 unsigned int port,i;
 for (port = 0; port < 2; port++) {
    struct Data220 *out = &g_aPadData[port];
    unsigned char *p, *pressure;
    int k;

    out->held = 0;
    out->pressed = 0;
    out->repeated = 0;
    out->analogHeld = 0;
    out->analogPressed = 0;
    out->analogRepeated = 0;
    p = out->analog + 7;
    for (k = 7; k >= 0; k--, p--)
        *p = 0;
    pressure = out->pressure;
    {
        unsigned char neutral = 127;
        p = out->extra + 3;
        for (k = 3; k >= 0; k--, p--)
            *p = neutral;
    }
    pressure += 11;
    for (k = 11; k >= 0; k--, pressure--)
        *pressure = 0;
 }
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
