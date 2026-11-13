/* Draft from legacy slot-E E320_colororder.c (self-contained layout; not yet merged into 062_evefctt.h).
   big5f: per-vertex helper reuses one pointer for both strips (one register per vertex index). */
#include "ee_macros.h"
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {u128 value;float element[4];} Vector;
typedef struct {u64 st;unsigned int rgba;float q;u64 xyz;} Vertex;
typedef struct {Vertex vertex[4];char tail[48];} Strip;
typedef struct Sheet {char prefix[64];Strip strip[2];char pad[80];float rotation[3];char pad2[56];unsigned short enabled;char pad3[6];unsigned short mode;char pad4[6];unsigned short frame,start,end,width,x,height,limit;char pad5[78];void(*update)(struct Sheet*);} Sheet;
extern u64 FIRE1_TEX;
extern int rand(void);
extern Sheet *getList(int);
extern void set_sheet_obj(Sheet*,Vector*,float,float,u64,unsigned short),_ControlSheetFirePillar(Sheet*);
static inline void SetVertexColor(Vertex *vertex,unsigned int rgba){vertex->q=1.0f;vertex->rgba=rgba;}
static inline void SetStripColor(Sheet *sheet,int k,unsigned int rgba){
 Vertex *vertex=&sheet->strip[0].vertex[k];
 SetVertexColor(vertex,rgba);
 vertex=&sheet->strip[1].vertex[k];
 SetVertexColor(vertex,rgba);
}
void _SetEffectFirePillarSheet(const Vector *source,int mode){
 Vector position;
 int random_frame,i;
 Sheet *sheet;
 ee_copy16(&position,source);random_frame=rand()%30;position.element[1]-=180.0f;
 i=0;do{
  sheet=getList(2);if(!sheet)return;
  set_sheet_obj(sheet,&position,180.0f,360.0f,FIRE1_TEX,128);
  position.element[1]-=60.0f;
  SetStripColor(sheet,0,0x80000000U);
  SetStripColor(sheet,1,0x80000000U);
  SetStripColor(sheet,2,0x80ffffffU);
  SetStripColor(sheet,3,0x80ffffffU);
  sheet->frame=((2-i)*10+random_frame)%32;sheet->update=_ControlSheetFirePillar;
  sheet->rotation[0]=0.0f;sheet->rotation[1]=0.0f;sheet->rotation[2]=0.0f;
  sheet->mode=mode;sheet->start=0;sheet->end=32;sheet->width=2;sheet->x=0;sheet->limit=32;sheet->height=32;
  sheet->enabled=1;
 i++;}while(i<2);
}
