/* Fire pillar sheet setup. */
#include "ee_macros.h"
typedef unsigned long long u64;
typedef struct {float element[4];} Vector __attribute__((aligned(16)));
typedef struct {u64 st;unsigned int rgba;float q;u64 xyz;} Vertex;
typedef struct {Vertex vertex[4];char tail[48];} Strip;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Sheet {
    char prefix[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_10[48];
    Strip strip[2];
    char pad160[80];
    float rotation[3];
    char pad1bc[56];
    unsigned short orientation;
    char pad1f6[6];
    unsigned short life;
    char pad1fe[6];
    unsigned short frame, first_frame, frame_count, delay, tick;
    unsigned short tile_width, tile_height;
    char pad212[78];
    void (*update)(struct Sheet *);
} Sheet;
#else
typedef struct Sheet {
    char prefix[64];
    Strip strip[2];
    char pad160[80];
    float rotation[3];
    char pad1bc[56];
    unsigned short orientation;
    char pad1f6[6];
    unsigned short life;
    char pad1fe[6];
    unsigned short frame, first_frame, frame_count, delay, tick;
    unsigned short tile_width, tile_height;
    char pad212[78];
    void (*update)(struct Sheet *);
} Sheet;
#endif
extern u64 FIRE1_TEX;
extern int rand(void);
extern Sheet *getList(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_sheet_obj(Sheet *, const Vector *, u64, unsigned short, float, float);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void set_sheet_obj(Sheet *, const Vector *, float, float, u64, unsigned short);
#endif
extern void _ControlSheetFirePillar(Sheet *);
static inline void SetVertexColor(Vertex *vertex,unsigned int rgba){vertex->rgba=rgba;vertex->q=1.0f;}
static inline void SetStripColor(Sheet *sheet,int k,unsigned int rgba){
 Vertex *vertex=&sheet->strip[0].vertex[k];
 SetVertexColor(vertex,rgba);
 vertex=&sheet->strip[1].vertex[k];
 SetVertexColor(vertex,rgba);
}
void _SetEffectFirePillarSheet(const Vector *source,int lifetime){
 Vector position;
 int random_frame,i;
 Sheet *sheet;
 ee_copy16(&position,source);random_frame=rand()%30;position.element[1]-=180.0f;
 i=0;do{
  sheet=getList(2);if(!sheet)return;
  set_sheet_obj(sheet,&position,180.0f,360.0f,FIRE1_TEX,128);
  position.element[1]-=60.0f;
  sheet->update=_ControlSheetFirePillar;
  SetStripColor(sheet,0,0x80000000U);
  SetStripColor(sheet,1,0x80000000U);
  SetStripColor(sheet,2,0x80ffffffU);
  SetStripColor(sheet,3,0x80ffffffU);
  sheet->frame=((2-i)*10+random_frame)%32;
  sheet->rotation[0]=0.0f;sheet->rotation[1]=0.0f;sheet->rotation[2]=0.0f;
  sheet->life = lifetime;
  sheet->first_frame = 0;
  sheet->frame_count = 32;
  sheet->delay = 2;
  sheet->tick = 0;
  sheet->tile_height = 32;
  sheet->tile_width = 32;
  sheet->orientation = 1;
 i++;}while(i<2);
}
