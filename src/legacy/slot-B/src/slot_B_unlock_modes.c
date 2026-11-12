typedef struct UnlockModes {unsigned char pad[0x1cf0];int completed[28];unsigned char pad2[0xbc];int sound;int pad3;int force;} UnlockModes;
extern UnlockModes gstatus;
extern unsigned char char_homeland[28];
static __inline__ int cleared(int homeland){int i,count=0;for(i=0;i<28;i++)if(gstatus.completed[i]&&char_homeland[i]==homeland)count++;return count;}
void set_sound_mode_flag(void){if(!gstatus.sound&&cleared(0)&&cleared(1)&&cleared(2))gstatus.sound=1;}
void set_select_force_flag(void){if(!gstatus.force&&cleared(0)&&cleared(1)&&cleared(2))gstatus.force=1;}
