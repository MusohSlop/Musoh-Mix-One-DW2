#include "035_particle.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#define MEMBER_OFFSET(type, member) ((unsigned int)__builtin_offsetof(type, member))   /* (no pointer made a number) */
#else
#define MEMBER_OFFSET(type, member) ((unsigned int)&((type *)0)->member)
#endif
#define BLOCK_WORD(bytes, member) \
 (*(unsigned int *)((bytes) + MEMBER_OFFSET(VuPart, block) + MEMBER_OFFSET(PBlock, member)))

void set_vu1_part_data(VuPart *p, float direction[4], float spread, float speed)
{
 PMatrix matrix;
 PVector offset, normal;
 unsigned int i, j;
 if (spread < 1.0f) {
  float x, z, length;
  sceVu0Normalize(normal.v, direction);
  ee_unit_matrix(&matrix);
  ee_vu0_rot_matrix_z(&matrix, &matrix, 0.0f);
  x = normal.v[0];
  z = normal.v[2];
  length = ee_vu0_sqrt(x * x + z * z);
  ee_vu0_rot_matrix_x(&matrix, &matrix, -ee_vu0_atan2(normal.v[1], length));
  ee_vu0_rot_matrix_y(&matrix, &matrix, ee_vu0_atan2(x, z));
 }
 for (i = 0; i < p->count; i++) {
  float *pos, *velocity;
  int *color;

#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* (PC: a block's VIF codes are not read: the natives take its vertices, native_stage.c) */
  {
   unsigned char *byte_base = (unsigned char *)p + i * sizeof(PBlock);

   BLOCK_WORD(byte_base, header[0]) = 0x01000404;
   BLOCK_WORD(byte_base, header[1]) = 0;
   BLOCK_WORD(byte_base, header[2]) = 0;
   BLOCK_WORD(byte_base, header[3]) = 0x6c0c8001;
   if (i == 0)
    p->block[0].tail[0] = 0x14000300;
   else
    BLOCK_WORD(byte_base, tail[0]) = 0x17000000;
  }
#endif
  {
   unsigned char *byte_base = (unsigned char *)p + i * sizeof(PBlock);
   PVertex *first = p->block[i].vertex;

   BLOCK_WORD(byte_base, tail[1]) = 0;
   pos = first->pos;
   BLOCK_WORD(byte_base, tail[2]) = 0;
   velocity = first->velocity;
   BLOCK_WORD(byte_base, tail[3]) = 0;
   color = first->color;
  }
  for(j=0;j<4;j++,pos+=12,velocity+=12,color+=12){
   float a,b,r;
   if(1.0f<spread){
    float c;
    a=(float)rand()*6.2831854820251465f*4.656612873077392578125e-10f;
    b=(float)rand()*6.2831854820251465f*4.656612873077392578125e-10f;
    c=(float)rand()*-3.1415927410125732f*4.656612873077392578125e-10f;
    r=(float)rand()*4.656612873077392578125e-10f;
    if(r<0.5f)r+=0.5f;
    r*=speed;
    offset.v[0]=r*ee_vu0_cos(a)*ee_vu0_cos(b);
    offset.v[1]=r*ee_vu0_sin(c);
    offset.v[2]=r*ee_vu0_cos(a)*ee_vu0_sin(b);
    offset.v[3]=0.0f;
   }else{
    a=(float)rand()*4.656612873077392578125e-10f*2.0f*3.1415927410125732f;
    b=(float)rand()*4.656612873077392578125e-10f;
    r=(float)rand()*4.656612873077392578125e-10f;
    if(r<0.5f)r+=0.5f;
    offset.v[0]=speed*spread*b*ee_vu0_cos(a);
    offset.v[1]=speed*spread*b*ee_vu0_sin(a);
    offset.v[3]=0.0f;
    offset.v[2]=speed*r;
    sceVu0ApplyMatrix(offset.v,&matrix,offset.v);
   }
   velocity[0]=offset.v[0]*p->speed;velocity[1]=offset.v[1]*p->speed;velocity[2]=offset.v[2]*p->speed;
   ee_copy16(pos,&p->position);
   color[0]=60;color[1]=60;color[2]=60;
   color[3]=fptosi(p->alpha*0.10000000149011612f);
  }
 }
}
