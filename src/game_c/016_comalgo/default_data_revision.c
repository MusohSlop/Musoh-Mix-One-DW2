struct Def429{unsigned short x,y,pad4,pad6,hp;unsigned char pad10[2],leader,kind,pad14[18];};
extern struct Def429 group_def_data[2][255];
extern struct {char pad[0x3dd4];int leader,kind;char pad1[0x3e90-0x3ddc];unsigned char character,pad2,difficulty,pad3[5];int scenario;} maindata;
extern struct {char pad[0x1cf0];int clear[28];} gstatus;
extern struct {char pad[0x17b2];struct {unsigned char leader,kind,pad[46];} character[28];} gstatus_init;
extern unsigned char char_homeland[28];extern signed char revision_data[4][3][2];
extern struct {char pad[60];signed char *data;} algo_buff;
void default_data_revision(void)
{
 int bonus,hpBonus,leaderDiff,kindDiff,divisor,i,j;struct Def429 *p;
 if(!gstatus.clear[maindata.character]){
  bonus=algo_buff.data[64+maindata.scenario*3+maindata.difficulty];
  hpBonus=algo_buff.data[70+maindata.scenario*3+maindata.difficulty];
 }else switch(char_homeland[maindata.character]){
  case 0:bonus=revision_data[0][maindata.difficulty][0];hpBonus=revision_data[0][maindata.difficulty][1];break;
  case 1:bonus=revision_data[1][maindata.difficulty][0];hpBonus=revision_data[1][maindata.difficulty][1];break;
  case 2:bonus=revision_data[2][maindata.difficulty][0];hpBonus=revision_data[2][maindata.difficulty][1];break;
  default:bonus=revision_data[3][maindata.difficulty][0];hpBonus=revision_data[3][maindata.difficulty][1];break;
 }
 {
 int leaderBonus=bonus;
 leaderDiff=maindata.leader-gstatus_init.character[maindata.character].leader;
 kindDiff=maindata.kind-gstatus_init.character[maindata.character].kind;
 if(maindata.difficulty==1)divisor=512;else if(maindata.difficulty==2)divisor=256;else divisor=1;
 p=&group_def_data[0][0];
 for(i=0;i<2;i++)for(j=0;j<255;j++,p++){
  int leader=p->leader+leaderBonus,kind=p->kind+bonus,hp;
  if(maindata.difficulty){leader+=kindDiff*leader/divisor;kind+=leaderDiff*kind/divisor;}
  if(leader<0)p->leader=0;else if(leader>255)p->leader=255;else p->leader=leader;
  if(kind<0)p->kind=0;else if(kind>255)p->kind=255;else p->kind=kind;
  hp=p->hp+hpBonus;if(hp<0)p->hp=0;else if(hp>400)p->hp=400;else p->hp=hp;
 }
}
}
