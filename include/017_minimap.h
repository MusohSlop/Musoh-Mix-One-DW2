#ifndef DW2_017_MINIMAP_H
#define DW2_017_MINIMAP_H
/* Shared types for /home/asuzuki/act3/sc/minimap.c */
#include "ee_macros.h"
typedef unsigned long long u64;
typedef struct MiniVector {float v[4];} MiniVector __attribute__((aligned(16)));
typedef struct MiniMatrix {float m[4][4];} MiniMatrix __attribute__((aligned(16)));
typedef union MiniFixed {int v[4];unsigned short h[8];} MiniFixed __attribute__((aligned(16)));
typedef struct MiniMapData {int toggle,enabled,size;unsigned char alpha;unsigned char pad[3];} MiniMapData;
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
#define MM_BUFFER (*(int*)0x70003ffc)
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
