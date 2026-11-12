typedef unsigned char u8; typedef unsigned short u16;
typedef struct MainData { u8 pad[15836]; int hp; u8 pad2[88]; u8 player; u8 pad3[15]; int service; } MainData;
typedef struct Unit { u8 pad[16]; u16 hp; u8 pad1[54]; int service; u8 rest[516]; } Unit;
typedef struct Group { Unit units[9]; u8 pad[16]; } Group;
typedef struct GroupDef { u8 pad[8]; u16 hp; u8 pad2[22]; } GroupDef;
typedef struct Info { u8 pad[42]; u16 hp; u8 pad1[20]; int service; u8 pad2[8]; void *def; } Info;
extern MainData maindata; extern Group *unit_group; extern GroupDef group_def_data[]; extern Info group_info[2][255];
void change_player_service_point(int add){Group*groups=unit_group;int v=groups[144].units[0].service+add;if(v>=10000)groups[144].units[0].service=9999;else groups[144].units[0].service=v;{Info*p=&group_info[0][maindata.player];p->service=unit_group[144].units[0].service;}}
