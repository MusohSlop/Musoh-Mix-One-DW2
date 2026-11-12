typedef struct {
 char pad0[15820]; int defeated,unknown,a,b,c,score,total_score;
 char pad1[32]; int record_count,unlock_flag;
 char pad2[96]; int total_hour,total_min,total_sec,stage_hour,stage_min,stage_sec,kingdom,unknown2;
 unsigned char character,stage,difficulty,round; int game_mode; char tail[8];
} MainData;
typedef struct {
 char prefix[5616],engi[448],pc[28][48]; int clear_flags[28];
 char pad[176]; int progress[3]; char pad2[12]; int unlock_flag; char tail[372];
} SaveData;
extern MainData maindata;
extern SaveData gstatus;
extern int gGameMode;
extern void RecordDataTouroku(int,int,int,int,int,int,int);
extern void set_pc_save_data(void*);
extern void set_engi_save_data(void*,int,int);
extern void set_engi_save_data_ending(void*,int,int);
extern void set_opening_edit_flag(void),set_sound_mode_flag(void),set_select_force_flag(void);
extern void set_can_use_chara(void),set_can_play_stage(void);
int set_save_data(void) {
 int mode=0;
 if(maindata.game_mode==4) {mode=1;if(maindata.round==4 && (gGameMode&128))mode=2;}
 if(!gstatus.unlock_flag && maindata.unlock_flag)gstatus.unlock_flag=1;
 switch(mode) {
 case 0: RecordDataTouroku(maindata.stage+3,maindata.character,maindata.score,maindata.defeated,maindata.stage_hour,maindata.stage_min,maindata.stage_sec);set_pc_save_data(gstatus.pc[maindata.character]);break;
 case 1: { int old=gstatus.progress[maindata.kingdom],next=maindata.round+1; if(old<next)old=next; gstatus.progress[maindata.kingdom]=old; }RecordDataTouroku(maindata.stage+3,maindata.character,maindata.score,maindata.defeated,maindata.stage_hour,maindata.stage_min,maindata.stage_sec);set_pc_save_data(gstatus.pc[maindata.character]);set_engi_save_data(gstatus.engi,maindata.round,maindata.kingdom);break;
 case 2:
 set_opening_edit_flag();{ int old=gstatus.progress[maindata.kingdom],next=maindata.round+1; if(old<next)old=next; gstatus.progress[maindata.kingdom]=old; }RecordDataTouroku(maindata.stage+3,maindata.character,maindata.score,maindata.defeated,maindata.stage_hour,maindata.stage_min,maindata.stage_sec);
 gstatus.clear_flags[maindata.character]=1;
 RecordDataTouroku(maindata.kingdom,maindata.character,maindata.total_score,maindata.record_count,maindata.total_hour,maindata.total_min,maindata.total_sec);
 set_pc_save_data(gstatus.pc[maindata.character]);set_sound_mode_flag();set_select_force_flag();
 set_engi_save_data_ending(gstatus.engi,maindata.round,maindata.kingdom);break;
 }
 set_can_use_chara();set_opening_edit_flag();set_can_play_stage();return mode;
}
