typedef unsigned long long u64;
typedef struct {char prefix[31376];int timer;float previous,target;int pad,slot,selected,direction,count,unknown,saved,frame,selecting_side,side;} CharSelect;
typedef struct {char prefix[16020];int mode;} MainData;
/* Updated by the VBlank handler main_callback; see the shared003_system.h audit. */
extern volatile u64 pad_data,pad_tr;
extern CharSelect *csel_buff;
extern MainData maindata;
extern int play_side_select;
extern unsigned char can_use_char[28],g_csel_char_table[28][2];
extern void msSeOnMenu(int,int);
int pad_charsel(void) {
 int result=3,i,next;
 if((pad_data&8) && (int)(pad_data&1)){result=2;goto reset;}
 if(!csel_buff->selecting_side) {
  if(maindata.mode==6 && (pad_tr&0x4000)){msSeOnMenu(4,112);result=1;goto reset;}
  if(csel_buff->timer>0)return result;
  if(pad_data&0x80) {
   int i;
   msSeOnMenu(1,112);
   csel_buff->direction=1;csel_buff->timer=10;csel_buff->previous=csel_buff->target;
   next=csel_buff->selected;
   for(i=0;i<28;i++) {
    int candidate=next-1;if(candidate<0)candidate=27;next=candidate;
    if(can_use_char[g_csel_char_table[next][0]]){csel_buff->selected=next;break;}
   }
   csel_buff->slot--;if(csel_buff->slot<0)csel_buff->slot=csel_buff->count-1;
  }else if(pad_data&0x20) {
   msSeOnMenu(1,112);
   csel_buff->direction=2;csel_buff->timer=10;csel_buff->previous=csel_buff->target;
   next=csel_buff->selected;
   for(i=0;i<28;i++) {
    int candidate=next+1;next=candidate%28;
    if(can_use_char[g_csel_char_table[next][0]]){csel_buff->selected=next;break;}
   }
   csel_buff->slot=(csel_buff->slot+1)%csel_buff->count;
  }else goto confirm;
 }else {
  if((pad_tr&0x80) && csel_buff->side==1){msSeOnMenu(0,112);csel_buff->side=0;}
  else if((pad_tr&0x20) && csel_buff->side==0){msSeOnMenu(0,112);csel_buff->side=1;}
  else if(pad_tr&0x4000){msSeOnMenu(4,112);result=1;csel_buff->timer=0;play_side_select=0;}
  else goto confirm;
 }
 goto done;
confirm:
 if(!(pad_tr&0x2008))goto done;
 msSeOnMenu(7,112);result=0;
reset:
 csel_buff->timer=0;
done:
 return result;
}
