#include "ee_macros.h"
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {u128 q;float f[4];} Vector __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a cont-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned at
   0x20 on x86-64 */
typedef struct {char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned short counter,mode;char pad2[12];Vector position;} EventBlast;
#else
typedef struct {char pad[16];unsigned short counter,mode;char pad2[12];Vector position;} EventBlast;
#endif
typedef struct {char data[112];} SheetVertices;
typedef struct {char header[32];SheetVertices vertices;} SheetPacket;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));SheetPacket packet[2];char pad2[128];Vector velocity;char pad3[48];unsigned short kind,enabled,type,alpha,pad4[3],mode;char pad5[4];unsigned short frame,subframe,width,x,y,height,limit;char pad6[78];void(*update)();void(*draw)();} Sheet;
#else
typedef struct {char pad[16];SheetPacket packet[2];char pad2[128];Vector velocity;char pad3[48];unsigned short kind,enabled,type,alpha,pad4[3],mode;char pad5[4];unsigned short frame,subframe,width,x,y,height,limit;char pad6[78];void(*update)();void(*draw)();} Sheet;
#endif
extern int g_bEventNow;
extern u64 SMOKE1_TEX;
extern Vector gZeroVector;
extern void UnlinkList(EventBlast*),UpdateEvBlast(void),draw_sheet(void);
extern Sheet *getList(int);
extern int rand(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memcpy(void*,const void*,__SIZE_TYPE__);
#else
extern void *memcpy(void*,const void*,unsigned);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_sheet_obj(Sheet*,Vector*,u64,unsigned short,float,float);
#define set_sheet_obj(s, p, w, h, t, a) (set_sheet_obj)(s, p, t, a, w, h)   /* PC: the definition takes the texture and alpha before the floats, as most callers pass them */
#else
extern void set_sheet_obj(Sheet*,Vector*,float,float,u64,unsigned short);
#endif
extern void SHEET_VERTEXsetRGBA(SheetVertices*,int,int,int,int,unsigned short);
void SetEvBlast(EventBlast *event) {
 int alpha=48,i,j;
 Sheet *sheet;
 Vector position;
 if(!g_bEventNow){UnlinkList(event);return;}
 sheet=getList(2);
 if(sheet) {
  if(event->mode==1){alpha=64-(event->counter>>2);if(alpha<0)alpha=0;}
  ee_copy16(&position,&event->position);
  position.f[0]+=((float)rand()*2000.0f)*0.0000000004656612873077392578125f;
  set_sheet_obj(sheet,&position,2400.0f,1600.0f,SMOKE1_TEX,(unsigned short)alpha);
  sheet->enabled=1;sheet->kind=2;sheet->type=3;
  for(i=0;i<2;i++){SheetVertices *vertices=&sheet->packet[i].vertices;for(j=0;j<4;j++)SHEET_VERTEXsetRGBA(vertices,j,166,153,134,(unsigned short)alpha);}
  sheet->frame=rand()%32;sheet->subframe=0;sheet->width=32;sheet->x=0;sheet->y=0;sheet->limit=32;sheet->height=32;
  ee_copy16(&sheet->velocity,&gZeroVector);
  sheet->mode=event->mode;
  sheet->update=UpdateEvBlast;sheet->draw=draw_sheet;
  event->counter++;
 }
}
