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

#endif
