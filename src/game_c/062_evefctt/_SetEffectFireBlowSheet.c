/* big5f: rewritten from the _SetEffectFirePillarSheet layout (per-vertex strip helper). */
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct {float element[4];} Vector;
typedef struct {u64 st;unsigned int rgba;float q;u64 xyz;} Vertex;
typedef struct {Vertex vertex[4];char tail[48];} Strip;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Sheet {char prefix[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_10[48];Strip strip[2];char pad[80];float rotation[3];char pad2[56];unsigned short enabled;char pad3[6];unsigned short mode;char pad4[6];unsigned short frame,start,end,width,x,height,limit;char pad5[78];void(*update)(struct Sheet*);} Sheet;
#else
typedef struct Sheet {char prefix[64];Strip strip[2];char pad[80];float rotation[3];char pad2[56];unsigned short enabled;char pad3[6];unsigned short mode;char pad4[6];unsigned short frame,start,end,width,x,height,limit;char pad5[78];void(*update)(struct Sheet*);} Sheet;
#endif
extern u64 FIRE1_TEX;
extern Sheet *getList(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_sheet_obj(Sheet*,Vector*,u64,unsigned short,float,float),_ControlSheetFireBlow(Sheet*);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void set_sheet_obj(Sheet*,Vector*,float,float,u64,unsigned short),_ControlSheetFireBlow(Sheet*);
#endif
static inline void SetVertexColor(Vertex *vertex,unsigned int rgba){vertex->q=1.0f;vertex->rgba=rgba;}
static inline void SetStripColor(Sheet *sheet,int k,unsigned int rgba){
 Vertex *vertex=&sheet->strip[0].vertex[k];
 SetVertexColor(vertex,rgba);
 vertex=&sheet->strip[1].vertex[k];
 SetVertexColor(vertex,rgba);
}
void _SetEffectFireBlowSheet(Vector *position,int mode){
 int i;
 Sheet *sheet;

 for(i=0;i<10;i++){
  sheet=getList(0);if(!sheet)return;
  position->element[1]+=40.0f;
  set_sheet_obj(sheet,position,960.0f,1240.0f,FIRE1_TEX,128);
  SetStripColor(sheet,0,0xffffffffU);
  SetStripColor(sheet,1,0xffffffffU);
  SetStripColor(sheet,2,0);
  SetStripColor(sheet,3,0);
  sheet->mode=mode;sheet->frame=0;sheet->start=0;
  sheet->rotation[0]=0.0f;sheet->rotation[1]=0.0f;sheet->rotation[2]=3.1415927f;
  sheet->end=32;sheet->width=0;sheet->x=0;sheet->limit=32;sheet->height=32;
  sheet->update=_ControlSheetFireBlow;
 }
}
