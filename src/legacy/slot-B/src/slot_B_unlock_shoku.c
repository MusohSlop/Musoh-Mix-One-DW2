typedef struct GameStatusUnlock {unsigned char unknown[0x1d60];int character_available[28];unsigned char unknown_1dd0[0x50];int field_1e20,field_1e24,field_1e28,field_1e2c;unsigned char unknown_tail[0x170];} GameStatusUnlock;
extern GameStatusUnlock gstatus;
extern unsigned char char_homeland[28];
void force_can_play_shoku_char(void) {int i;for(i=0;i<28;i++)if(char_homeland[i]==2)gstatus.character_available[i]=1;}
