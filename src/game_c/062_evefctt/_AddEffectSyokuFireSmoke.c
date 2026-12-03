/* Draft from legacy slot-F add_fire_smoke.c (self-contained layout; not yet merged into 062_evefctt.h). */
#include "ee_macros.h"
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union Vector {u128 bits;float values[4];} Vector;
typedef struct Vertex {u64 st;unsigned color;float q;u64 xyz;} Vertex;
typedef struct Strip {Vertex vertices[4];char tail[48];} Strip;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Sheet {char prefix[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_10[48];Strip strip[2];char gap[80];float rotation[3];char gap2[64];unsigned short life,left,age,unused,size_x,size_y,first,second,third,fourth,fifth;char gap3[14];Vector origin;char gap4[48];void(*update)(struct Sheet*);} Sheet;
#else
typedef struct Sheet {char prefix[64];Strip strip[2];char gap[80];float rotation[3];char gap2[64];unsigned short life,left,age,unused,size_x,size_y,first,second,third,fourth,fifth;char gap3[14];Vector origin;char gap4[48];void(*update)(struct Sheet*);} Sheet;
#endif
extern Sheet *getList(int);
extern int rand(void);
extern u64 SMOKE1_TEX;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_sheet_obj(Sheet*,const Vector*,u64,unsigned short,float,float);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void set_sheet_obj(Sheet*,const Vector*,float,float,u64,unsigned short);
#endif
extern void _ControlEffectSyokuFireSmoke(Sheet*);
static inline void Color(Vertex* v,unsigned color){v->q=1.0f;v->color=color;}
static inline void ColorPair(Sheet* sheet,int n,unsigned color){Vertex* v=&sheet->strip[0].vertices[n];Color(v,color);v=&sheet->strip[1].vertices[n];Color(v,color);}
void _AddEffectSyokuFireSmoke(const Vector *position){
 Sheet *sheet=getList(2);
 if(sheet){
  set_sheet_obj(sheet,position,500.0f,500.0f,SMOKE1_TEX,128);
  ColorPair(sheet,0,0xff4040ffU);
  ColorPair(sheet,1,0xff4040ffU);
  ColorPair(sheet,2,0xff4040ffU);
  ColorPair(sheet,3,0xff4040ffU);
  sheet->rotation[0]=0;sheet->rotation[1]=0;
  sheet->rotation[2]=((float)rand()*0x1p-31f)*3.1415927410125732f;
  sheet->third=0;sheet->first=64;sheet->second=3;
  sheet->size_x=32;sheet->size_y=32;sheet->fifth=32;sheet->fourth=32;
  sheet->update=_ControlEffectSyokuFireSmoke;
  sheet->life=300;
  sheet->left=sheet->life-rand()%10-10;sheet->age=0;
  ee_copy16(&sheet->origin,position);
 }
}
