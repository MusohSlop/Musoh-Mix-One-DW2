typedef struct DemoProgress {unsigned char pad[0x1dd0];int stages_a[8],stages_b[8];unsigned char pad2[0x20];int force_stage;} DemoProgress;
extern DemoProgress gstatus;
extern unsigned char demo_use_stage_table[8];
static __inline__ int can_play(int stage){int can_play=0;if(gstatus.force_stage||gstatus.stages_a[stage]||gstatus.stages_b[stage])can_play=1;return can_play;}
int calc_reset_stage_demo_table(void){int count=0,i;for(i=0;i<8;i++)if(can_play(i)&&!demo_use_stage_table[i])count++;if(!count){for(i=0;i<8;i++)if(can_play(i)&&i!=4&&i!=2&&i!=5&&i!=7){count++;demo_use_stage_table[i]=0;}}return count;}
