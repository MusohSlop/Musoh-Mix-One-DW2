#ifndef DW2_035_PARTICLE_H
#define DW2_035_PARTICLE_H
/* Shared types for /home/asuzuki/act3/sc/particle.c (VU1 particle objects) */
#include "ee_macros.h"
typedef struct PVector {float v[4];} PVector __attribute__((aligned(16)));
typedef struct PMatrix {float m[4][4];} PMatrix __attribute__((aligned(16)));
typedef struct PVertex {float pos[4],velocity[4];int color[4];} PVertex;
typedef struct PBlock {unsigned int header[4];PVertex vertex[4];unsigned int tail[4];} PBlock;
typedef struct VuPart {
 unsigned char p[0xc0];PBlock block[10];unsigned char p1[0x160];
 PVector position;
 unsigned short alpha,age,count,mode;
 float size,speed,life,rate;unsigned char gap[8];
 PVector origin;unsigned char tail[32];int id,state;
} VuPart;
extern void sceVu0Normalize(float*,float*),sceVu0ScaleVector(float*,float*,float);
extern void sceVu0ApplyMatrix(float*,PMatrix*,float*);
extern int rand(void),fptosi(float);
#endif
