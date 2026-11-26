#ifndef DW2_016_COMALGO_H
#define DW2_016_COMALGO_H
/* Shared declarations for /home/asuzuki/act3/sc/comalgo.c (TU 016). Names are reconstructions;
   offsets are evidenced by the original code. */

typedef unsigned int ComU128 __attribute__((mode(TI)));
typedef union { float f[4]; ComU128 q; } ComVec;
typedef struct { unsigned short first, count; } MapTargetIndex;
typedef struct { unsigned short x, y; } MapTargetPoint;

extern MapTargetIndex map_target_index[16][16];
extern MapTargetPoint map_target_data[640];
extern int rand(void);
extern int CollisionDetectUnitLine(float *, float *, int);

/* The US release passes a mode to the setup readers (1 = new battle); the Japanese ones take none. */
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
extern void read_data(int), init_map_info(int);
#define COMALGO_READ_DATA() read_data(1)
#define COMALGO_INIT_MAP_INFO() init_map_info(1)
#else
extern void read_data(void), init_map_info(void);
#define COMALGO_READ_DATA() read_data()
#define COMALGO_INIT_MAP_INFO() init_map_info()
#endif

#endif
