#ifndef DW2_035_PARTICLE_H
#define DW2_035_PARTICLE_H
/* Shared types for /home/asuzuki/act3/sc/particle.c (VU1 particle objects) */
#include "ee_macros.h"
typedef struct PVector {float v[4];} PVector __attribute__((aligned(16)));
typedef struct PMatrix {float m[4][4];} PMatrix __attribute__((aligned(16)));
typedef struct PVertex {float pos[4],velocity[4];int color[4];} PVertex;
typedef struct PBlock {unsigned int header[4];PVertex vertex[4];unsigned int tail[4];} PBlock;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct VuPart {
 unsigned char p[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 unsigned char dw2_p10[0xb0];PBlock block[10];unsigned char p1[0x160];
 PVector position;
 unsigned short alpha,age,count,mode;
 float size,speed,life,rate;unsigned char gap[8];
 PVector origin;unsigned char tail[32];int id,state;
} VuPart;
#else
typedef struct VuPart {
 unsigned char p[0xc0];PBlock block[10];unsigned char p1[0x160];
 PVector position;
 unsigned short alpha,age,count,mode;
 float size,speed,life,rate;unsigned char gap[8];
 PVector origin;unsigned char tail[32];int id,state;
} VuPart;
#endif
extern void sceVu0Normalize(float*,float*),sceVu0ScaleVector(float*,float*,float);
extern void sceVu0ApplyMatrix(float*,PMatrix*,float*);
extern int rand(void),fptosi(float);
extern VuPart *part_convP[20];
extern unsigned char gVif1Packet[2][32];
extern int gGameMode;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *, int, __SIZE_TYPE__);
#else
extern void *memset(void *, int, unsigned int);
#endif
extern void *sceDmaGetChan(int);
extern void sceDmaSend(void *, void *);
extern void sceVif1PkCnt(void *, int);
extern void sceVif1PkAlign(void *, int, int);
extern void sceVif1PkAddDataN(void *, void *, int);
extern void sceVif1PkTerminate(void *);
extern void particle_matrix_send(VuPart *, int);
extern void send_myself_vu1(VuPart *, int);
#endif
