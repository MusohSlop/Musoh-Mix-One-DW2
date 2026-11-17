typedef union {
 struct {
  unsigned short x, y, pad4, pad6, hp;
  unsigned char leader, pad11[3], flags, pad15[4], kind, pad20[12];
 } fields;
 unsigned long long words[4];
} __attribute__((aligned(8))) Group;
typedef struct {Group groups[255];} Army;
extern Army group_def_data[2];
typedef struct {char pad[0x3e10];int controller;char pad1[0x3e38-0x3e14];unsigned char player;char pad2[0x3e90-0x3e39];union{unsigned short battle;unsigned char leader;} selected;char pad3[6];int side;} Main;
extern Main maindata;
extern unsigned char algo_buff[80],char_homeland[28];
extern void *memcpy(void*,const void*,unsigned);extern void *memalign(int,int);extern void free(void*);
void set_player_num(void) {
 int found=0,i,home;Group *g;Army *temp;
 if(maindata.side==0) {
  if(maindata.selected.battle==0x116) {
   const Group *replacement;
   unsigned long long first, second;
   unsigned char flags;

   g=&group_def_data[1].groups[201];
   replacement=g+49;
   first=replacement->words[0];
   second=replacement->words[1];
   flags=g->fields.flags;
   g->words[0]=first;
   g->words[1]=second;
   g->words[2]=replacement->words[2];
   g->fields.flags=flags;
   g->words[3]=replacement->words[3];
   maindata.player = 251;
   group_def_data[0].groups[251].fields.leader = maindata.selected.leader;
   algo_buff[38] = algo_buff[35] = found = 1;
  } else {
   g=group_def_data[0].groups;for(i=0;i<255;i++,g++) {
    if(maindata.selected.leader==15 || maindata.selected.leader==16) {
     if(g->fields.leader==15 || g->fields.leader==16) {
      maindata.player=i;group_def_data[0].groups[i].fields.leader=maindata.selected.leader;found=1;break;
     }
    } else if(maindata.selected.leader==g->fields.leader && g->fields.kind!=4 && g->fields.kind!=1) {maindata.player=i;found=1;break;}
   }
  }
 } else {
  g=group_def_data[1].groups;for(i=0;i<255;i++,g++) {
   if(maindata.selected.leader==15 || maindata.selected.leader==16) {
    if(g->fields.leader==15 || g->fields.leader==16) {
     maindata.player=i;group_def_data[1].groups[i].fields.leader=maindata.selected.leader;found=1;break;
    }
   } else if(maindata.selected.leader==g->fields.leader && g->fields.kind!=4 && g->fields.kind!=1) {maindata.player=i;found=1;break;}
  }
 }
 if(!found) {
  home=char_homeland[maindata.selected.leader]<3?char_homeland[maindata.selected.leader]:3;
  maindata.player=home-5;
  group_def_data[maindata.side].groups[maindata.player].fields.leader=maindata.selected.leader;
 }
 g=&group_def_data[maindata.side].groups[maindata.player];
 g->fields.flags=maindata.controller*2+3;
 if(maindata.side==1) {
  temp=memalign(16,sizeof(Army));memcpy(temp,&group_def_data[0],sizeof(Army));memcpy(&group_def_data[0],&group_def_data[1],sizeof(Army));memcpy(&group_def_data[1],temp,sizeof(Army));free(temp);
 }
}
