typedef unsigned long long u64;
typedef struct Command416 {unsigned count;int id,x,y,width,height;unsigned short type,special;} Command416;
typedef struct Row416 {Command416 main,sub[7];} Row416;
typedef struct Menu416 {Command416 title;Row416 rows[8];} Menu416;
typedef struct Option416 {char pad[0x38d70];int ended,ticks,unused,menu,pending;unsigned selected;char gap[0x38ed8-0x38d88];u64 trigger,repeat;} Option416;
extern Option416 *ocp;extern Menu416 ost[];
extern struct {unsigned values[8][8];char gap[0x1e1c-256];int enabled3,enabled6;} gstatus;
extern u64 pad_tr,pad_rp,opad[14];
extern void OptionMCardKPutsClear(void),OSeBatsu(void),OSeMaru(void),OSeMove(void),kSndWrapBGMstop(void),OBGMTestPlayingKPuts(int),kSndWrapFlush(int);
extern int OptionSpecialCommand(int,Command416*),OptionSpecialCommand2(int,Command416*);
static __inline__ void Exit416(void){kSndWrapBGMstop();OBGMTestPlayingKPuts(0);kSndWrapFlush(1);if(!ocp->menu)ocp->ended=1;else ocp->pending=0;}
static __inline__ int Adjustable416(unsigned type){int result=0;if(type<5){result=1;if(type<2)result=0;}return result;}
int OptionMainInput(int frame)
{
 unsigned count=ost[ocp->menu].title.count;
 Command416 *command=&ost[ocp->menu].rows[ocp->selected].main;
 unsigned i,result=0;
 ocp->repeat=pad_rp;ocp->trigger=pad_tr;
 for(i=0;i<14;i++){
  switch(ocp->trigger&opad[i]){
  case 0x4000:OptionMCardKPutsClear();OSeBatsu();Exit416();return 0;
  case 0x2000:OptionMCardKPutsClear();OSeMaru();
   if(ocp->selected==count-1){Exit416();}
   else {if(!ocp->menu)ocp->pending=ocp->selected+1;if(OptionSpecialCommand(frame,command)){result=1;goto done;}}
   result=0;goto done;
  case 0x400:default:
  switch(ocp->repeat&opad[i]){
  case 0x10:
   OptionMCardKPutsClear();OSeMove();ocp->selected=ocp->selected?ocp->selected-1:count-1;
   if(!gstatus.enabled6&&!ocp->menu&&ocp->selected==6)ocp->selected=5;
   if(!gstatus.enabled3&&ocp->menu==3&&ocp->selected==3)ocp->selected=2;
   return 0;
  case 0x40:
   OptionMCardKPutsClear();OSeMove();ocp->selected=(ocp->selected+1)%count;
   if(!gstatus.enabled6&&!ocp->menu&&ocp->selected==6)ocp->selected=7;
   if(!gstatus.enabled3&&ocp->menu==3&&ocp->selected==3)ocp->selected=4;
   return 0;
  case 0x80:
   if(Adjustable416(command->type)){
    unsigned value;OSeMove();value=gstatus.values[ocp->menu][ocp->selected];
    switch((unsigned)command->type){case 2:case 4:value=value?value-1:command->count-1;break;case 3:value=value?value-1:0;break;}
    gstatus.values[ocp->menu][ocp->selected]=value;OptionSpecialCommand2(frame,command);
   }return 0;
  case 0x20:
   if(Adjustable416(command->type)){
    unsigned value;OSeMove();value=gstatus.values[ocp->menu][ocp->selected];
    switch((unsigned)command->type){case 2:case 4:value=(value+1)%command->count;break;case 3:value++;if(value>command->count-1)value=command->count-1;break;}
    gstatus.values[ocp->menu][ocp->selected]=value;OptionSpecialCommand2(frame,command);
   }return 0;
  }
  }
 }
 done:return result;
}
