typedef struct GameStatusChecks {unsigned char unknown[0x1d60];int character_available[28];int stages_a[8];int stages_b[8];unsigned char unknown_1e10[0x1c];int force_char,force_stage;unsigned char unknown_tail[0x16c];} GameStatusChecks;
extern GameStatusChecks gstatus;
int check_can_use_chara_org(int c){int r;if(gstatus.force_char)r=1;else r=gstatus.character_available[c]!=0;return r;}
