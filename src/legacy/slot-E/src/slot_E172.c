typedef struct {char pad[38];unsigned char character;} Unit;
typedef struct {char pad[32];Unit *unit;char tail[12];} PlayerData;
typedef struct {char pad[1748];int selection,condition;char pad2[264];int depth;char pad3[8];unsigned char branches[8];} EventState;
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
