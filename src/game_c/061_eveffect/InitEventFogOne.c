#include "region.h"
/* EU (SLES_500.57): 50 Hz, the fog life base is 5/6 (270 -> 225). */
#if DW2_PAL
#define FOG_ONE_LIFE 225
#elif DW2_REGION >= DW2_REGION_US
#define FOG_ONE_LIFE 270
#else
#define FOG_ONE_LIFE 270
#endif
typedef unsigned long long u64;
typedef struct {char header[32];char vertices[112];} Packet;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the list node's next and prev pointers named, the packets 16-aligned (029_effect.h) */
typedef struct Sheet {char header[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Packet packets[2];char texture[48];float position[4];char pad0[72];int state;char pad1[64];unsigned short flag,counter,field512,kind,texture_id,u0,v0,u1,v1,u2,v2;char pad2[14];float velocity[4];char pad3[48];void(*exec)();void(*draw)();} Sheet;
#else
typedef struct Sheet {char header[16];Packet packets[2];char texture[48];float position[4];char pad0[72];int state;char pad1[64];unsigned short flag,counter,field512,kind,texture_id,u0,v0,u1,v1,u2,v2;char pad2[14];float velocity[4];char pad3[48];void(*exec)();void(*draw)();} Sheet;
#endif
extern Sheet *getList(int);
extern void set_sheet_obj(Sheet*,float*,u64,unsigned short,float,float),set_fog_sheet_obj(Sheet*),SHEET_VERTEXsetRGBA(void*,int,int,int,int,unsigned short),Setsheet_objST(Sheet*),sceVu0ScaleVector(float*,float*,float);
extern void ExecEventFogOne(),DrawEventFogOne();
extern float g_fFogYPos[7],g_fFogSpeed[7];
extern u64 SMOKE1_TEX;
void InitEventFogOne(float *position,int type,float *velocity,int alpha,unsigned short kind) {
 Sheet *sheet=getList(2);
 u64 texture;
 int i,j;
 if(!sheet)return;
 sheet->kind=kind;
 texture=0;
 if(type<7){texture=SMOKE1_TEX;sheet->position[1]+=g_fFogYPos[type];}
 set_sheet_obj(sheet,position,texture,(unsigned short)alpha,6000.0f,6000.0f);
 set_fog_sheet_obj(sheet);
 sheet->state=0;
 for(i=1;i>=0;i--) {
  void *vertices=sheet->packets[i].vertices;
  for(j=0;j<4;j++)SHEET_VERTEXsetRGBA(vertices,j,254,233,132,(unsigned short)alpha);
 }
 sheet->texture_id=32;sheet->u0=32;sheet->v0=64;sheet->u1=0;sheet->v1=0;sheet->u2=32;sheet->v2=32;
 Setsheet_objST(sheet);
 sceVu0ScaleVector(sheet->velocity,velocity,type<7?g_fFogSpeed[type]:1.0f);
 sheet->exec=ExecEventFogOne;sheet->flag=1;sheet->draw=DrawEventFogOne;sheet->counter=type*10+FOG_ONE_LIFE;
}
