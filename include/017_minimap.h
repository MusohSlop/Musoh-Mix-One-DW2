#include "frame_parity.h"
#ifndef DW2_017_MINIMAP_H
#define DW2_017_MINIMAP_H
/* Shared types for /home/asuzuki/act3/sc/minimap.c */
#include "ee_macros.h"
typedef unsigned long long u64;
typedef struct MiniVector {float v[4];} MiniVector __attribute__((aligned(16)));
typedef struct MiniMatrix {float m[4][4];} MiniMatrix __attribute__((aligned(16)));
typedef union MiniFixed {int v[4];unsigned short h[8];} MiniFixed __attribute__((aligned(16)));
typedef struct MiniMapData {int enabled,visible,size;unsigned char alpha,toggle,buffer,force;float xy[8][2];} MiniMapData;
/* GS sprite vertex inside a VIF/GIF packet: RGBAQ, UV, XYZ2 */
typedef struct MiniVertex {u64 rgbaq;u64 uv;unsigned short x,y;unsigned int z;} MiniVertex;
typedef struct CompassGif {u64 tag[2];MiniVertex vertex[4];} CompassGif;
typedef struct CompassPacket {unsigned char header[32];CompassGif gif;} CompassPacket;
/* group map: 256 sprite packets after a 32-byte VIF/GIF header */
typedef struct MapSprite {u64 texture,pad;MiniVertex v[4];} MapSprite;
typedef struct MapBuffer {unsigned char header[32];MapSprite sprite[256];} MapBuffer;
extern MapBuffer map_buff[2];
extern u64 *gulClutData;
#define MM_ALPHA(c,a) ((c)=((c)&0xffffffff00ffffffULL)|((u64)(a)<<24))
/* draw-list buffers (packet data double-buffered by MM_BUFFER) */
typedef struct MiniUnit {unsigned char pad[8];signed char row,col;unsigned char pad2[18];unsigned char dead;} MiniUnit;
typedef struct UnitBuff {unsigned char packet[192];MiniUnit *unit;int visible,timer;float distance;} UnitBuff;
typedef struct GroupBuff {unsigned char packet[192];void *info;int timer,visible,pad;} GroupBuff;
typedef struct PlayerGroup {unsigned char packet[384];void *info;int timer,visible,pad;} PlayerGroup;
typedef struct PlayerBuff {unsigned char packet[384];MiniUnit *unit;int visible;} PlayerBuff;
typedef struct FocusBuff {unsigned char packet[192];int active;float x,z;int timer;} FocusBuff;
typedef struct VifPacket {unsigned char data[32];} VifPacket;
extern int gGameMode;
extern VifPacket gVif1Packet[2];
extern unsigned char m_a_env_on[2][160],map_u_buff[2][3104],map_u_buff4[2][3616];
extern GroupBuff group_buff[2][255];
extern PlayerGroup pgroup_buff;
extern FocusBuff focus_buff[2][8][3];
extern UnitBuff unit_buff[324],player_buff_child[8];
extern PlayerBuff player_buff;
extern unsigned char field_wall_data[33][33];
extern void sceVif1PkRef(VifPacket*,void*,int,int,int,int);
extern void set_minimap_group_unit(float*,float*),set_minimap_group_focus(float*,float*),set_minimap_unit(void);
#define MM_BUFFER (DW2_FRAME_PARITY)
extern MiniMapData mm_data;
extern float mini_map_data[][4];
extern CompassPacket compass[2];
extern void GetViewRotStability(MiniVector*);
extern void ScaleMatrix(MiniMatrix*,MiniVector*);
extern void sceVu0TransMatrix(MiniMatrix*,MiniMatrix*,MiniVector*);
extern void sceVu0ApplyMatrix(MiniVector*,MiniMatrix*,MiniVector*);
extern void sceVu0FTOI4Vector(MiniFixed*,MiniVector*);
extern void set_minimap_group_map(float*,float*);
extern void set_minimap_unit_map(float*,float);
extern void set_minimap_unit_unit(float*,MiniMatrix*);
extern void set_minimap_unit_compass(float);
#endif
