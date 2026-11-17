#include "ee_macros.h"
typedef unsigned long long U64;

typedef struct __attribute__((aligned(16))) {float x,y,z,w;
 } Vector;

typedef struct __attribute__((aligned(16))) {Vector column[4];
 } Matrix;

typedef struct {char prefix[32];
Matrix matrix;
 } ArrowMatrixRecord;

typedef struct {unsigned char prefix[41],palette;
 } ArrowOwner;

typedef struct {Vector velocity,position,previous;
ArrowOwner *owner;
int age,mode;
short active,reserved;
 } Arrow;

extern Arrow gArrowBuf[];

extern unsigned char gArrowLW[];

extern int gArrowNowNum,gGameMode;

extern U64 gLocusTex0;

extern void sceVu0ApplyMatrix(Vector*,const Matrix*,const Vector*);

extern void TransMatrix(Matrix*,const Vector*);

/* Aligned, overlap-safe copy: snapshots all columns before writing. */
static __inline__ void copy_matrix(void *dst, const void *src)
{
    const ee_u128 *from = (const ee_u128 *)src;
    ee_u128 *to = (ee_u128 *)dst;
    ee_u128 a = from[0], b = from[1], c = from[2], d = from[3];
    to[0] = a;
    to[1] = b;
    to[2] = c;
    to[3] = d;
}

static __inline__ void set_tag(void *address,U64 texture) {U64 *tag=(U64*)address;
tag[0]=texture;
tag[1]=7;
 }
int SetArrow2(Vector *position,Vector *angles,ArrowOwner *owner,int mode){
 int index=gArrowNowNum;
Arrow *arrow;
Matrix *matrix;
U64 tex;
unsigned char *packet,*base=gArrowLW;
int owner_type;
float speed;

 Vector velocity={0.0f,0.0f,64.0f,1.0f};

 gArrowNowNum=(index+1)%50;

 arrow=&gArrowBuf[index];

 arrow->position.x=position->x;
arrow->position.y=position->y;
arrow->position.z=position->z;
arrow->position.w=1.0f;

 arrow->age=0;
arrow->mode=mode;
arrow->active=1;
arrow->reserved=0;
arrow->owner=owner;

 arrow->previous.x=position->x;
arrow->previous.y=position->y;
arrow->previous.z=position->z;
arrow->previous.w=1.0f;

 ee_vu0_rotzyx((base+index*64)+32,angles);

 speed=64.0f;
if((gGameMode&0x12)==2)speed=36.0f;
velocity.z=speed;

 matrix=(Matrix*)((index*64+32)+base);

 sceVu0ApplyMatrix(&arrow->velocity,matrix,&velocity);
arrow->velocity.w=0.0f;

 TransMatrix(matrix,&arrow->position);
((ArrowMatrixRecord*)(base+index*64))->matrix.column[3].w=0.0f;

 copy_matrix(base+index*64+4080,base+index*64+32);

 owner_type=0;
if(owner)owner_type=owner->palette;

 tex=gLocusTex0+((U64)owner_type<<38);

 packet=base+index*16;

 set_tag(packet+3232,tex);
set_tag(packet+7280,tex);

 return 1;

}
