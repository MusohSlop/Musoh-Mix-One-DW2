typedef struct Light448 {float position[4],color[4],radius,pad[3];unsigned flags,phase;float amount,pad60;} Light448;
extern Light448 *Stage_lightp;
void stage_eff_light_anim(unsigned random)
{
 int i;Light448*p=Stage_lightp+1;
 for(i=0;i<31&&p->position[0]!=0.0f;i++,random<<=1,p++){
  if(p->flags&1){
   float delta;
   unsigned step;
   if(p->phase>=32){delta=0.01f;p->amount+=0.01;}
   else {delta=-0.01f;p->amount-=0.01;}
   if(p->amount>0.25){p->amount=0.24f;delta=0.0f;}
   else if(p->amount<-0.25){p->amount=-0.24f;delta=0.0f;}
   step = (random & 7) + 1;
   p->color[0]+=delta;p->color[1]+=delta;p->color[2]+=delta;p->position[1]+=delta*500.0f;
   p->flags&=~1;p->phase=(p->phase+step)&63;
  }
 }
}
