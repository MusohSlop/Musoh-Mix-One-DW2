typedef unsigned char B;
typedef struct GroupType {B pad[16];B kind;} GroupType;
typedef struct Group {B pad[48];B control;B pad2[2];B target;B pad3[24];GroupType*data;} Group;
typedef struct Main {B pad[15928];B player;} Main;
extern Main maindata;
extern int check_around_field(Group*,int,int),check_contact_group(Group*,int,int);
extern void set_situation_begin_battle(Group*,int);
int check_start_battle(Group*g,int around,int mode){
 int found=0;
 if(check_around_field(g,around,mode)){
  if(g->control==1&&g->data->kind<5&&check_contact_group(g,maindata.player,mode)){
   g->target=maindata.player;found=1;set_situation_begin_battle(g,maindata.player);
  }
  if(!found){int target;for(target=0;target<255;++target){if(check_contact_group(g,target,mode)){
   g->target=target;found=1;set_situation_begin_battle(g,target);break;
  }}}
 }
 return found;
}
