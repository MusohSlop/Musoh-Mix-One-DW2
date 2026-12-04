typedef struct {char pad[38];unsigned char character;} Unit;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[32];Unit *unit;char tail[0]; void *dw2_p24[3];} PlayerData;
#else
typedef struct {char pad[32];Unit *unit;char tail[12];} PlayerData;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[928]; void *dw2_p3a0[20]; char dw2_pad_3f0[12]; void *dw2_p3fc[2]; char dw2_pad_404[4]; void *dw2_p408; char dw2_pad_40c[4]; void *dw2_p410; char dw2_pad_414[52]; void *dw2_p448[2]; char dw2_pad_450[4]; void *dw2_p454; char dw2_pad_458[4]; void *dw2_p45c; char dw2_pad_460[52]; void *dw2_p494[2]; char dw2_pad_49c[4]; void *dw2_p4a0; char dw2_pad_4a4[4]; void *dw2_p4a8; char dw2_pad_4ac[52]; void *dw2_p4e0[2]; char dw2_pad_4e8[4]; void *dw2_p4ec; char dw2_pad_4f0[4]; void *dw2_p4f4; char dw2_pad_4f8[52]; void *dw2_p52c[2]; char dw2_pad_534[4]; void *dw2_p538; char dw2_pad_53c[4]; void *dw2_p540; char dw2_pad_544[52]; void *dw2_p578[2]; char dw2_pad_580[4]; void *dw2_p584; char dw2_pad_588[4]; void *dw2_p58c; char dw2_pad_590[52]; void *dw2_p5c4[2]; char dw2_pad_5cc[4]; void *dw2_p5d0; char dw2_pad_5d4[4]; void *dw2_p5d8; char dw2_pad_5dc[216]; void *dw2_p6b4; char dw2_pad_6b8[28];int selection,condition;char pad2[28]; void *dw2_p6f8[54]; void *dw2_p7d0; char dw2_pad2_7d4[16];int depth;char pad3[8];unsigned char branches[8];} EventState;
#else
typedef struct {char pad[1748];int selection,condition;char pad2[264];int depth;char pad3[8];unsigned char branches[8];} EventState;
#endif
extern PlayerData gPlayerData;
extern EventState _sMotEveData;
static inline short *scan_command(short *p,int *commands,int count,int *found) {
 int i;
 for(;;p+=16)for(i=0;i<count;i++)if(commands[i]==p[0]){*found=commands[i];return p;}
}
short *g_EventSetIf(short *p) {
 int truth=0,i;
 switch(p[1]) {
 case 1:for(i=0;i<p[2];i++)if(p[i+3]==gPlayerData.unit->character){truth=1;break;}break;
 case 2:for(i=0;i<p[2];i++)if(p[i+3]==_sMotEveData.selection){truth=1;break;}break;
 case 3:truth=_sMotEveData.condition!=0;break;
 }
 if(truth)_sMotEveData.branches[_sMotEveData.depth]=1;
 else {
  int commands[3],found;
  i=0;
  _sMotEveData.branches[_sMotEveData.depth]=0;
  p+=16;
  do {
   if(!i){commands[0]=32;commands[1]=33;commands[2]=34;p=scan_command(p,commands,3,&found);}
   else {commands[0]=32;commands[1]=34;p=scan_command(p,commands,2,&found);}
   if(found==32)i++;else i--;
   p+=16;
  }while(i>=0);
  p-=32;
 }
 _sMotEveData.depth++;
 return p;
}
