struct Work185{unsigned char pad[288],count[8],repeat[8];};
struct Out185{unsigned short digital[3];unsigned char held,pressed,repeated,analog[8],extra[4],pressure[12];};
extern unsigned g_ui32Repeat1st,g_ui32Repeat2nd;
extern void GetAnalogValue(void*,unsigned char*,unsigned char*);
void SetAnalogData(void*cur,void*old,struct Work185*work,struct Out185*out){
 unsigned char prev[8],now,was,repeat;unsigned i;int held;unsigned char pressed;
 GetAnalogValue(cur,out->analog,out->extra);
 GetAnalogValue(old,prev,0);
 now=0;was=0;
 for(i=0;i<8;i++){
  if(out->analog[i]>64)now|=1<<i;
  if(prev[i]>64)was|=1<<i;
 }
 pressed=now&~was;held=now&was;repeat=0;
 for(i=0;i<8;i++){
  if((held>>i)&1){
   if(work->count[i]<g_ui32Repeat1st){
    if(++work->count[i]>=g_ui32Repeat1st)repeat|=1<<i;
   }else{
    if(++work->repeat[i]>=g_ui32Repeat2nd){work->repeat[i]=0;repeat|=1<<i;}
   }
  }else{work->count[i]=0;work->repeat[i]=0;}
 }
 out->held=now;out->pressed|=pressed;out->repeated|=repeat|pressed;
}
