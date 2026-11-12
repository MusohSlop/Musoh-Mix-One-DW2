typedef struct UnlockProgress {unsigned char unknown[0x1cf0];int completed[28];int available[28];unsigned char unknown1[0x5c];int force_char;unsigned char unknown_tail[0x170];} UnlockProgress;
extern UnlockProgress gstatus;
extern unsigned char char_homeland[28];
extern int set_can_use_chara_org(int);
int check_clear_homeland(int homeland){int i,count=0;for(i=0;i<28;i++)if(gstatus.completed[i]&&char_homeland[i]==homeland)count++;return count;}
void set_can_use_chara(void){int i,all=1;for(i=0;i<28;i++){if(!gstatus.available[i]){if(set_can_use_chara_org(i))gstatus.available[i]=1;else all=0;}}if(all)gstatus.force_char=1;}
