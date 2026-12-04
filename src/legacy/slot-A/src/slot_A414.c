#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef unsigned char u8; typedef unsigned short u16;
typedef struct MainData { u8 pad[15836]; int hp; u8 pad2[88]; u8 player; u8 pad3[15]; int service; } MainData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 pad[16]; u16 hp; u8 pad1[54]; int service; u8 rest[36]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; u8 dw2_rest_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_rest_8c_90[128]; void *dw2_p110[3]; u8 dw2_dw2_dw2_rest_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_dw2_rest_8c_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_rest_8c_1a0[92]; void *dw2_p1fc; u8 dw2_rest_200[28]; void *dw2_p21c; u8 dw2_rest_220[48]; } Unit;
#else
typedef struct Unit { u8 pad[16]; u16 hp; u8 pad1[54]; int service; u8 rest[516]; } Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); Unit units[9]; u8 pad[12]; void *dw2_p14dc; } Group;
#else
typedef struct Group { Unit units[9]; u8 pad[16]; } Group;
#endif
typedef struct GroupDef { u8 pad[8]; u16 hp; u8 pad2[22]; } GroupDef;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Info { u8 pad[42]; u16 hp; u8 pad1[20]; int service; u8 pad2[8]; DW2_REL32(void) def; } Info;
#else
typedef struct Info { u8 pad[42]; u16 hp; u8 pad1[20]; int service; u8 pad2[8]; void *def; } Info;
#endif
extern MainData maindata; extern Group *unit_group; extern GroupDef group_def_data[]; extern Info group_info[2][255];
void change_player_service_point(int add){Group*groups=unit_group;int v=groups[144].units[0].service+add;if(v>=10000)groups[144].units[0].service=9999;else groups[144].units[0].service=v;{Info*p=&group_info[0][maindata.player];p->service=unit_group[144].units[0].service;}}
