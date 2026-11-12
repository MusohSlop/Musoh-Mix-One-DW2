typedef struct StageProgress {unsigned char pad[0x1dd0];int stage[2][8];unsigned char pad2[0x20];int all;} StageProgress;
extern StageProgress gstatus;
extern int set_can_play_stage_org(int,int);
void set_can_play_stage(void){int side,i,all=1;for(side=0;side<2;side++)for(i=0;i<8;i++)if(!gstatus.stage[side][i]){if(set_can_play_stage_org(side,i))gstatus.stage[side][i]=1;else all=0;}if(all)gstatus.all=1;}
