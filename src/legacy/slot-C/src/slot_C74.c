extern int gGameMode;
extern struct {unsigned char active,pad1,event,pad3;int timer,text;unsigned char padc,count;unsigned short ids[32];unsigned char tail[2498];} situation_data;
extern int KPutsR2LChk(int),set_message(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void KWindowSetCentering(int),set_situation_minimap(int,void*),KPutsSeatCaution(int,int),KPutsClearL2L(int);
#else
extern void KWindowSetCentering(int),set_situation_minimap(int,int),KPutsSeatCaution(int,int),KPutsClearL2L(int);
#endif
void set_situation_disp(void) {
 if(gGameMode&0xf2) {
  if(situation_data.ids[0]!=0x107&&situation_data.ids[0]!=0x108)return;
  if((gGameMode&0x12)!=0x12)return;
 }
 if(situation_data.event)return;
 if(situation_data.active) {
  if(KPutsR2LChk(situation_data.text)==1) {
   if(situation_data.timer>0) {situation_data.timer--;return;}
   if(situation_data.count) {
    situation_data.text=set_message(situation_data.text);KWindowSetCentering(0);return;
   }
   set_situation_minimap(0,0);KPutsSeatCaution(0,0);KPutsClearL2L(situation_data.text);return;
  }
  if(KPutsR2LChk(situation_data.text)==0)situation_data.active=0;
  return;
 }
 if(situation_data.count) {
  situation_data.active=1;situation_data.text=0x40100;
  situation_data.text=set_message(256);KWindowSetCentering(0);return;
 }
 set_situation_minimap(0,0);
}
