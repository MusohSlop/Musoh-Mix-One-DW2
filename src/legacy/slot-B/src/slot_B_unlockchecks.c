typedef struct GameStatusChecks {unsigned char unknown[0x1d60];int character_available[28];int stages_a[8];int stages_b[8];unsigned char unknown_1e10[0x1c];int force_char,force_stage;unsigned char unknown_tail[0x16c];} GameStatusChecks;
extern GameStatusChecks gstatus;
int check_can_play_stage(int stage){int can_play=0;if(gstatus.force_stage||gstatus.stages_a[stage]||gstatus.stages_b[stage])can_play=1;return can_play;}
extern unsigned char char_homeland[28],stage_homeland[48];
int get_play_side(int stage,int character){int side=stage_homeland[char_homeland[character]+stage*6];if(side==2)side=0;return side;}
