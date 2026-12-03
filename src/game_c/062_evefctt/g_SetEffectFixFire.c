#include "ee_macros.h"
#include "059_evefunc.h"

typedef union Vector {
    float v[4];
    u128 bits;
} Vector;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the list node's next and prev pointers, the packets' 16-alignment and the draw pointer named
   (029_effect.h's Sheet: 0x280 bytes on x86-64) */
typedef struct Sheet {
    char prefix[8];
    void *dw2_p8[2];
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char dw2_prefix_10[0x1b0 - 0x10];
    Vector rotation;
    float uv[8];
    float scale[4];
    unsigned short blend_mode;
    char pad1f2[10];
    unsigned short life, age;
    char pad200[4];
    unsigned short frame, first_frame, frame_count, delay, tick;
    unsigned short tile_width, tile_height;
    char pad212[14];
    Vector anchor;
    char pad230[48];
    void (*update)(struct Sheet *, int); /* 0x260, called with the frame index */
    void *dw2_p264;
    char tail[16 - 2 * sizeof(void *)];
} Sheet;
#else
typedef struct Sheet {
    char prefix[0x1b0];
    Vector rotation;
    float uv[8];
    float scale[4];
    unsigned short blend_mode;
    char pad1f2[10];
    unsigned short life, age;
    char pad200[4];
    unsigned short frame, first_frame, frame_count, delay, tick;
    unsigned short tile_width, tile_height;
    char pad212[14];
    Vector anchor;
    char pad230[48];
    void (*update)(struct Sheet *, int); /* 0x260, called with the frame index */
    char tail[12];
} Sheet;
#endif

extern Vector *_pfPos[2];
extern u64 FIRE1_TEX, SMOKE1_TEX;
extern Sheet *getList(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_sheet_obj(Sheet *, const Vector *, u64, unsigned short, float, float);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void set_sheet_obj(Sheet *, const Vector *, float, float, u64, unsigned short);
#endif
extern void _ControlSheetFire(Sheet *, int);
extern void _ControlEffectFireSmoke(Sheet *, int);

void g_SetEffectFixFire(EveFire *fire){
 Sheet *sheet;float fire_size;unsigned short lifetime;float size;
 float direction[4];
 {
  EveObj *object=(EveObj *)fire->object[0];
  float height=fire->position[1];
  _pfPos[0]=(Vector *)object->position;
  object=(EveObj *)fire->object[1];
  fire->position[1]=height-80.0f;
  _pfPos[1]=(Vector *)object->position;
 }
 lifetime=fire->counter;
 direction[0]=0.0f;direction[1]=0.0f;direction[2]=0.0f;direction[3]=1.0f;
 sheet=getList(2);
 fire_size=60.0f;
 if(sheet){
  set_sheet_obj(sheet,(const Vector *)fire->position,fire_size,fire_size,FIRE1_TEX,255);
  sheet->life=lifetime;
  sheet->delay=2;
  sheet->rotation.v[0]=0;sheet->rotation.v[1]=0;sheet->rotation.v[2]=0;
  sheet->frame=0;sheet->first_frame=0;sheet->frame_count=32;sheet->tick=0;
  sheet->age=0;sheet->scale[0]=0;sheet->scale[1]=0;sheet->tile_height=32;
  sheet->tile_width=32;
  sheet->update=_ControlSheetFire;
 }
 lifetime=fire->counter;sheet=getList(2);
 if(sheet){
  size=(float)rand()*4.656612873077392578125e-10f*20.0f+40.0f;
  fire->position[1]-=30.0f;
  set_sheet_obj(sheet,(const Vector *)fire->position,size,size,SMOKE1_TEX,128);
  ee_copy16(&sheet->anchor,&fire->position);
  sheet->blend_mode=3;sheet->life=lifetime;
  sheet->delay=2;
  sheet->rotation.v[0]=0;sheet->rotation.v[1]=0;sheet->rotation.v[2]=0;
  sheet->frame=32;sheet->first_frame=0;sheet->frame_count=32;sheet->tick=0;sheet->tile_height=32;
  sheet->tile_width=32;
  sheet->update=_ControlEffectFireSmoke;
 }
}
