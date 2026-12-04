typedef struct MainData {unsigned char unknown[0x3e38],group_id;} MainData;
typedef struct GroupInfo {unsigned char data[80];} GroupInfo;
extern MainData maindata;
extern GroupInfo group_info[];
extern unsigned char *enemy_for_check_org,*enemy_for_check,*unit_group;
extern unsigned int gGameMode;
extern void unit_algo_one(void*,GroupInfo*,void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void player_algo(void*context){GroupInfo*group=&group_info[maindata.group_id];unsigned char*check=enemy_for_check_org+0xff0;unsigned char*unit=unit_group+(__SIZEOF_POINTER__ == 8 ? 144*0x1730 : 0xbbe00);enemy_for_check=check;if(gGameMode&8)unit_algo_one(context,group,unit);}
#else
void player_algo(void*context){GroupInfo*group=&group_info[maindata.group_id];unsigned char*check=enemy_for_check_org+0xff0;unsigned char*unit=unit_group+0xbbe00;enemy_for_check=check;if(gGameMode&8)unit_algo_one(context,group,unit);}
#endif
