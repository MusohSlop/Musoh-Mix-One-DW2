typedef unsigned char u8; typedef unsigned short u16;
typedef struct MainData { u8 pad[15836]; int hp; u8 pad2[88]; u8 player; u8 pad3[15]; int service; } MainData;
typedef struct Unit { u8 pad[16]; u16 hp; u8 pad1[54]; int service; u8 rest[516]; } Unit;
typedef struct Group { Unit units[9]; u8 pad[16]; } Group;
typedef struct GroupDef { u8 pad[8]; u16 hp; u8 pad2[22]; } GroupDef;
typedef struct Info { u8 pad[42]; u16 hp; u8 pad1[20]; int service; u8 pad2[8]; void *def; } Info;
extern MainData maindata; extern Group *unit_group; extern GroupDef group_def_data[]; extern Info group_info[2][255];
void change_player_hp(int delta){maindata.hp+=delta;if(maindata.hp>400)maindata.hp=400;{GroupDef*d=&group_def_data[maindata.player];Info*p=&group_info[0][maindata.player];Group*g=unit_group+144;u16 hp=maindata.hp;g->units[0].hp=hp;p->hp=hp;d->hp=hp;}}
