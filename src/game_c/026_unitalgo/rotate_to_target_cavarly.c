#include "ee_macros.h"
/* Self-contained: this unit predates include/026_unitalgo.h and keeps its own view of CavUnit. */
typedef struct {float x,y,z,w;} Vec;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 021_frame.h Frame (a horse is one; a unit has its frame at 0x50): motion pointer 0x78, horse 0xa0,
   motion 0xa8, angle 0xb4, pivot 0x1d0, input 0x21c */
typedef struct {char pad[__SIZEOF_POINTER__ == 8 ? 0x58 : 60];unsigned short motion;} Horse;
typedef struct {char p0[__SIZEOF_POINTER__ == 8 ? 0x78 : 116];unsigned int *status;char p1[__SIZEOF_POINTER__ == 8 ? 32 : 16];Horse *horse;unsigned short motion;char p2[__SIZEOF_POINTER__ == 8 ? 10 : 6];float heading;char p3[__SIZEOF_POINTER__ == 8 ? 280 : 264];Vec position;char p4[60];short inputX,inputZ;} CavUnit;
#else
typedef struct {char pad[60];unsigned short motion;} Horse;
typedef struct {char p0[116];unsigned int *status;char p1[16];Horse *horse;unsigned short motion;char p2[6];float heading;char p3[264];Vec position;char p4[60];short inputX,inputZ;} CavUnit;
#endif
extern int get_direction(float*,Vec*,Vec*),fptosi(float);
static __inline__ float Normalize(float angle) {
 if(angle>3.1415927410125732f)return angle-6.2831854820251465f;
 if(angle<=-3.1415927410125732f)return angle+6.2831854820251465f;
 return angle;
}
static __inline__ float Dist2(Vec *a,Vec *b,float *delta) {
 delta[0]=a->x-b->x;delta[1]=a->z-b->z;
 return delta[0]*delta[0]+delta[1]*delta[1];
}
static __inline__ void RotateTowards(CavUnit *unit,Vec *point){
 float angle;
 if(get_direction(&angle,&unit->position,point))angle=0.0f;
 else{angle-=unit->heading;angle=ee_fabs_mask(Normalize(angle));}
 if(angle<1.5707963705062866f||!(*unit->status&0x80)){
  unit->inputX=fptosi(point->x-unit->position.x);
  unit->inputZ=fptosi(point->z-unit->position.z);
 }
}
void rotate_to_target_cavarly(CavUnit *unit,Vec *target) {
 Vec point;float delta[2];float direction=unit->heading+0.7853981852531433f;
 float cosine,sine,distance;int close,special;
 if(direction < -1.5707963705062866f)direction=1.5707963705062866f;
 else if(direction<0.0f)direction=3.1415927410125732f;
 else if(direction<1.5707963705062866f)direction=-1.5707963705062866f;
 else direction=0.0f;
 ee_vu0_sincos(direction,&sine,&cosine);
 close=0;special=0;
 point.x=target->x+sine*130.0f;point.z=target->z+cosine*130.0f;
 point.y=target->y;point.w=target->w;
 delta[0]=unit->position.x-point.x;delta[1]=unit->position.z-point.z;distance=delta[0]*delta[0]+delta[1]*delta[1];
 if((unsigned int)(unit->motion-1)<5)special=1;
 else if((*unit->status&0x08000000)&&unit->horse){if((unsigned int)(unit->horse->motion-7)<7)special=1;}
 if(special)distance-=1600.0f;else distance-=25.0f;
 if(distance<0.0f)close=1;
 if(close)return;
 RotateTowards(unit,&point);
}
