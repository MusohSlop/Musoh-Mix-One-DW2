typedef unsigned char u8;
extern unsigned int gGameMode;
extern struct {u8 pad[36];char*unit;u8 tail[8];} gPlayerData;
extern struct {int group,visible;int other;u8 fade,toggle,unknown,force;} mm_data;
extern void move_minimap_group_unit(void),move_minimap_unit_unit(void),move_minimap_group_focus(void);
void set_minimap(void){int fade;if(!(gGameMode&0x12)&&(*(unsigned int*)(gPlayerData.unit+404)&0x100)){if(mm_data.group){mm_data.toggle=0;mm_data.group=0;}else mm_data.toggle^=1;}if(!mm_data.force&&(gGameMode&0x12)==2)return;fade=mm_data.fade;if(mm_data.visible){fade+=3;if(fade>30)fade=30;}else{fade-=3;if(fade<0)fade=0;}mm_data.fade=fade;if(mm_data.toggle||mm_data.group)move_minimap_group_unit();else move_minimap_unit_unit();move_minimap_group_focus();}
