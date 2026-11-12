typedef unsigned long long u64;
extern int TitleLoadDisp,TitleLoadTimer;
extern unsigned char TitleLoadPkt[2][2304],gVif1Packet[2][32];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void TITLE_LoadDraw(void){
 if(TitleLoadDisp){
  unsigned char *packet=TitleLoadPkt[*(int*)0x70003ffc];
  int timer=TitleLoadTimer+160,i,c[3];
  u64 *p=(u64*)(packet+176);
  for(i=0;i<11;i++){
   int phase=timer%160;
   if(phase<8){c[1]=c[0]=128+phase*15;c[2]=128-phase*4;}
   else if(phase<16){phase=16-phase;c[1]=c[0]=128+phase*15;c[2]=128-phase*4;}
   else {c[0]=c[1]=c[2]=128;}
   *p=(u64)c[0]|((u64)c[1]<<8)|((u64)c[2]<<16)|0x80000000ULL|0x100000000ULL;
   timer-=2;p+=26;
  }
  sceVif1PkRef(gVif1Packet[*(int*)0x70003ffc],packet,144,0,0,0);
  TitleLoadTimer++;
 }
}
