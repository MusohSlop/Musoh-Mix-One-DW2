#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[128];float *matrix[2];char tail[0]; void *dw2_p88; char dw2_tail_8c[4];} Bone;
#else
typedef struct {char pad[128];float *matrix[2];char tail[8];} Bone;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
typedef struct {
    char pad[8];
    void *owner;
    Bone *bones;
    void *packet[2], *motion, *model;
    char pad20[2];
    short count;
    char pad36[8];
    short lock;
    char pad46[2];
    Dw2DisplayGeometry geometry;
    Dw2DisplayMotionBlock face_motion;
    unsigned char pad21c4[0x21d8 - 0x21c4];
    int kind;
} Object;
DW2_DISPLAY_CHECK(ObjectSize, sizeof(Object) == (__SIZEOF_POINTER__ == 8 ? 0x2240 : 0x21dc));
DW2_DISPLAY_CHECK(ObjectKind, DW2_DISPLAY_AT(Object, kind, 0x21d8, 0x223c));
#else
typedef struct {char pad[12];Bone *bones;char pad16[18];short count;char pad36[8];short lock;char pad46[8664-46];int kind;} Object;
#endif
extern void get_lw(Bone*),swing_object(Object*);
void calc_lwm(Object *object) {
 unsigned i;Bone *bone;float saved[4];
 if(object->kind==1) {
  get_lw(&object->bones[7]);get_lw(&object->bones[4]);get_lw(&object->bones[19]);get_lw(&object->bones[16]);get_lw(&object->bones[10]);get_lw(&object->bones[13]);
 } else if(object->kind==0) {
  get_lw(&object->bones[8]);get_lw(&object->bones[9]);get_lw(&object->bones[11]);get_lw(&object->bones[22]);get_lw(&object->bones[23]);get_lw(&object->bones[26]);get_lw(&object->bones[27]);get_lw(&object->bones[30]);get_lw(&object->bones[31]);get_lw(&object->bones[32]);get_lw(&object->bones[33]);
  bone=&object->bones[34];
  for(i=34;i<(object->count>41?41:object->count);i++,bone++)get_lw(bone);
  for(;i<object->count;i++,bone++) {
   if(object->lock>0){float *m=bone->matrix[(DW2_FRAME_PARITY)^1];saved[0]=m[12];saved[1]=m[13];saved[2]=m[14];}
   get_lw(bone);
   if(object->lock>0){float *m=bone->matrix[DW2_FRAME_PARITY];m[12]=saved[0];m[13]=saved[1];m[14]=saved[2];}
  }
 } else {
  bone=object->bones;for(i=0;i<object->count;i++,bone++)get_lw(bone);
 }
 swing_object(object);
}
