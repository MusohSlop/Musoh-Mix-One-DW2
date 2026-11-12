typedef struct GameStatusUnlock {unsigned char unknown[0x1d60];int character_available[28];unsigned char unknown_1dd0[0x50];int field_1e20,field_1e24,field_1e28,field_1e2c;unsigned char unknown_tail[0x170];} GameStatusUnlock;
extern GameStatusUnlock gstatus;
void set_opening_edit_flag(void) {if(!gstatus.field_1e20 && gstatus.field_1e2c)gstatus.field_1e20=1;}
extern unsigned char char_homeland[28];
