typedef struct {char pad[0x2e70];int timer,previous,current,direction;} StageSelect121;
extern StageSelect121 *ssel_buff;
extern unsigned char can_use_stage[8];
extern volatile unsigned long long pad_data;
extern unsigned long long pad_tr;
extern int msSeOnMenu(int,int);
static __inline__ int ResetPressed(void){return pad_data&1;}
int pad_stagesel(void)
{
 int result=3,index,i;
 if(pad_data&8)if(ResetPressed()){result=2;goto reset_timer;}
 if(ssel_buff->timer>0)return result;
 if(pad_data&128){
  msSeOnMenu(0,112);ssel_buff->timer=10;ssel_buff->previous=ssel_buff->current;ssel_buff->direction=1;
  index=ssel_buff->current;
  for(i=0;i<8;i++){index--;if(index<0)index=7;if(can_use_stage[index]){ssel_buff->current=index;break;}}
 }else if(pad_data&32){
  msSeOnMenu(0,112);ssel_buff->direction=2;ssel_buff->timer=10;ssel_buff->previous=ssel_buff->current;
  index=ssel_buff->current;
  for(i=0;i<8;i++){index++;index%=8;if(can_use_stage[index]){ssel_buff->current=index;break;}}
 }else if(pad_tr&0x2008){msSeOnMenu(7,112);result=0;reset_timer:ssel_buff->timer=0;}
 return result;
}
