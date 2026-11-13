/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D192.c (wave 2, n5c). */
struct Input192{unsigned char pad[2];unsigned short buttons;unsigned char analog[4],pressure[12];};
struct Work192{unsigned char pad[256],count[16],repeat[16];};
struct Out192{unsigned short held,pressed,repeated;unsigned char analogHeld,analogPressed,analogRepeated,analog[8],extra[4],pressure[12];};
extern unsigned g_ui32Repeat1st,g_ui32Repeat2nd;
extern int g_bSoftReset;
extern void SetAnalogData(void*,void*,void*,void*);
void CheckPadDataSub(struct Input192*cur,struct Input192*old,struct Work192*work,struct Out192*out){
 unsigned short now,was,pressed,repeat;int held,i;
 for(i=0;i<12;i++)out->pressure[i]=cur->pressure[i];
 was=~old->buttons;now=~cur->buttons;pressed=now&~was;
 if(!g_bSoftReset)g_bSoftReset=(now&1)&&((pressed&8)||((pressed&1)&&(now&8)));
 held=now&was;repeat=0;
 for(i=0;i<16;i++){
  if((held>>i)&1){
   if(work->count[i]<g_ui32Repeat1st){
    if(++work->count[i]>=g_ui32Repeat1st)repeat|=1<<i;
   }else{
    if(++work->repeat[i]>=g_ui32Repeat2nd){work->repeat[i]=0;repeat|=1<<i;}
   }
  }else{work->count[i]=0;work->repeat[i]=0;}
 }
 out->held=now;out->pressed|=pressed;out->repeated|=repeat|pressed;
 SetAnalogData(cur,old,work,out);
 out->held|=(out->analogHeld&15)<<4;
 out->pressed|=(out->analogPressed&15)<<4;
 out->repeated|=(out->analogRepeated&15)<<4;
}
