#define OC_REGION_ONLY
#include "047_option.h"
#if DW2_REGION >= DW2_REGION_EU
#define OC_POOL_COUNT 30   /* messages in the shadow pool from OC_POOL_SPLIT */
#else
#define OC_POOL_COUNT 18
#endif
#if DW2_REGION >= DW2_REGION_EU
#define OC_ROW_PITCH 32   /* menu row pitch (PAL screen) */
#else
#define OC_ROW_PITCH 28
#endif
/* Option message/image activation. Native 144-byte packet traversal and GS
   primitive/alpha/rectangle helpers follow the exact option-screen siblings.
   Command.code preserves both the original word tag reads and low-half type reads. */
#include "003_system.h"
#include "069_setprim.h"

typedef struct OptionAnimation {
    int active, type, data[8];
} OptionAnimation;

typedef struct Message {
    int active, style, packet;
    OptionAnimation animation[2];
    struct Message *next;
} Message;

typedef struct List {
    int flags;
    Message *head;
} List;

typedef struct Graphic {
    u64 texture, primitive;
    GsprmGourTexVtx vertex[4];
} Graphic;

typedef struct Packet {
    unsigned char header[32];
    Graphic graphic;
} Packet;

typedef struct Option {
    unsigned char header[0x140];
    Packet packets[2][OC_PACKETS];
    unsigned char gap[0x38db0 - 0x35180];
    int bgm;
    unsigned int text;
    unsigned char gap1[(0x38eec + OC_GROW) - 0x38db8];
    List list[OC_LISTS];
    Message pool[OC_PACKETS];
} Option;

typedef struct Command {
    int unused, id, arg, y, xpos, ypos;
    union {
        unsigned int flags;
        struct { unsigned short type, special; } part;
    } code;
} Command;

typedef struct Menu {
    Command title;
    Command row[8][8];
} Menu;
#if DW2_PLATFORM == DW2_PLATFORM_PC
typedef struct MenuPc { Command title; Command row[9][8]; } MenuPc;   /* (047_option.h, OC_PAGE_PTR) */
#define MenuView MenuPc
#else
#define MenuView Menu
#endif

typedef struct Image {
    int type, blend, unused, x, y, w, h;
    int tail[4];
} Image;

typedef struct OptionStatus {
    int value[8][8];
    unsigned char gap[0x1e1c - 0x100];
    int unlocked, opening;
    unsigned char tail[0x1fa0 - 0x1e24];
} OptionStatus;

extern Option *ocp;
extern Menu ost[8];
extern Image oid[96];
#if DW2_REGION >= DW2_REGION_FR
extern char bgmtest_title[19][45];
#elif DW2_REGION >= DW2_REGION_US
extern char bgmtest_title[19][39];
#else
extern char bgmtest_title[19][23];
#endif
extern OptionStatus gstatus;
extern void OCommandMsgSetPos(int,int,int,int,int),OCommandKageMake(int,Command*),OBGMTestKPutsEria(int);
extern int KPuts(const char*);
static inline Packet *GetPacket(int frame,int index){return (Packet*)((char*)ocp+(frame*OC_FRAME_SIZE+0x140))+index;}
static __inline__ void Enable(int id,int enabled){
 if(id>=OC_LISTS)return;
 if(!gstatus.opening&&id==104){ocp->list[id].flags=0;return;}
 if(!gstatus.unlocked&&(id==14||id==126)){ocp->list[id].flags=0;return;}
 ocp->list[id].flags=enabled;
}
static __inline__ void Mode(int frame,int id,int on){
 Message*m;if(id>=OC_LISTS)return;m=ocp->list[id].head;
 while(m){Packet*p=GetPacket(frame,m->packet);p->graphic.primitive=!on?860ULL:796ULL;m=m->next;}
}
static __inline__ void Color(Graphic*p,u64 alpha){
 u64 a=p->vertex[0].rgbaq,b=p->vertex[1].rgbaq,c=p->vertex[2].rgbaq,d=p->vertex[3].rgbaq;
 a=(a&0xffffffff00ffffffULL)|(alpha<<24);b=(b&0xffffffff00ffffffULL)|(alpha<<24);
 c=(c&0xffffffff00ffffffULL)|(alpha<<24);d=(d&0xffffffff00ffffffULL)|(alpha<<24);
 p->vertex[0].rgbaq=a;p->vertex[1].rgbaq=b;p->vertex[2].rgbaq=c;p->vertex[3].rgbaq=d;
}
static __inline__ void Alpha(int frame,int id,u64 alpha){
 Message*m;if(id>=OC_LISTS)return;m=ocp->list[id].head;
 while(m){Graphic*p=&GetPacket(frame,m->packet)->graphic;Color(p,alpha);m=m->next;}
}
static __inline__ int Value(int menu, unsigned int row, Command *command)
{
    unsigned int type;
    int valid;

    if (menu >= 8 || row >= 8)
        return 0;
    type = command->code.part.type;
    valid = 0;
    if (type < 5)
        valid = type >= 2;
    if (valid)
        return gstatus.value[menu][row];
    return 0;
}
static __inline__ void ImageEnable(int id,int on){if(id<96)ocp->list[id].flags=on;}
static __inline__ int *ImageWidth(int id)
{
    Image *image = oid;
    int *width = &image->w;

    return (int *)((char *)width + id * (int)sizeof(Image));
}
static __inline__ void SetSpritePos(Graphic*p,int x,int y,int w,int h,int z){
 int x0=x+gScreenX,x1=x0+w,y0=gScreenY+y/gResV_div,y1=y0+h/gResV_div;
 p->vertex[0].xyz.x=x0<<4;p->vertex[0].xyz.y=y0<<4;p->vertex[0].xyz.z=z;
 p->vertex[1].xyz.x=x1<<4;p->vertex[1].xyz.y=y0<<4;p->vertex[1].xyz.z=z;
 p->vertex[2].xyz.x=x0<<4;p->vertex[2].xyz.y=y1<<4;p->vertex[2].xyz.z=z;
 p->vertex[3].xyz.x=x1<<4;p->vertex[3].xyz.y=y1<<4;p->vertex[3].xyz.z=z;
}
static __inline__ void ImagePos(int frame,int id,int x,int y,int w,int h){
 if(id<96)SetSpritePos(&GetPacket(frame,ocp->list[id].head->packet)->graphic,x,y,w,h,0);
}
static __inline__ u64 Prim(int primitive,int shading,int texture,int fog,unsigned blend,int antialias,int fixedUV,int context,int fixed){
 return (u64)primitive|((u64)shading<<3)|((u64)texture<<4)|((u64)fog<<5)|((u64)blend<<6)|((u64)antialias<<7)|((u64)fixedUV<<8)|((u64)context<<9)|((u64)fixed<<10);
}
#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix)     ((u64)(prim) | ((u64)(iip) << 3) | ((u64)(tme) << 4) |      ((u64)(fge) << 5) | ((u64)(abe) << 6) | ((u64)(aa1) << 7) |      ((u64)(fst) << 8) | ((u64)(ctxt) << 9) | ((u64)(fix) << 10))
static __inline__ void ImageMode(int frame,int id,unsigned int blend){
 int index;if(id>=96)return;index=ocp->list[id].head->packet;
 GetPacket(frame,index)->graphic.primitive=SCE_GS_SET_PRIM(4,1,oid[index].type,0,blend,0,1,1,0);
}
static __inline__ void Color2(Graphic*p,u64 alpha){
 p->vertex[0].rgbaq=(p->vertex[0].rgbaq&0xffffffff00ffffffULL)|(alpha<<24);
 p->vertex[1].rgbaq=(p->vertex[1].rgbaq&0xffffffff00ffffffULL)|(alpha<<24);
 p->vertex[2].rgbaq=(p->vertex[2].rgbaq&0xffffffff00ffffffULL)|(alpha<<24);
 p->vertex[3].rgbaq=(p->vertex[3].rgbaq&0xffffffff00ffffffULL)|(alpha<<24);
}
static __inline__ void ImageAlpha(int frame,int id,u64 alpha){if(id<96)Color2(&GetPacket(frame,ocp->list[id].head->packet)->graphic,alpha);}
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* The two SOUND OPTIONS meters have separate packets. Borrow their
   end caps, track and fill during Modifications, without touching volume. */
int PcOptionMeterWidth(void)
{
    return oid[8].x + oid[8].w;
}

void PcOptionMeter(int frame, int meter, int x, int y, int percent, int alpha)
{
    int start = meter == 1 ? 6 : 10;
    int id;
    for (id = start; id < start + 4; ++id) {
        int w = oid[id].w;
        if (id == start + 3)
            w = (oid[start + 1].w * percent + 50) / 100;
        ImageEnable(id, w && alpha);
        if (!w || !alpha) continue;
        ImagePos(frame, id, x + oid[id].x, y + oid[id].y, w, oid[id].h);
        ImageMode(frame, id, alpha < 128 || oid[id].blend);
        ImageAlpha(frame, id, alpha);
    }
}
#endif
static __inline__ void ClearShadow(void)
{
    int n;
    Message *message;
    List *list = &ocp->list[96];

    list->flags = 0;
    list->head = 0;
    message = &ocp->pool[96];
    for (n = OC_POOL_COUNT - 1; n >= 0; n--, message++) {
        message->active = 0;
        message->style = 0;
        message->next = 0;
    }
}
void OCommandMsgOnOff(int frame,int menu,int selected,int on,int shadow){
 MenuView*table;Command*command,*first,*cell;unsigned int row,sub;int x,y,value,id;
 Command*title;
 if(menu>=8)return;
 table=OC_PAGE_PTR(MenuView,menu);title=&table->title;
 Enable(title->id+97,on);OCommandMsgSetPos(frame,title->id+97,title->xpos,title->ypos,title->arg);
 first=&table->row[0][0];
 Mode(frame,title->id+97,on);Alpha(frame,title->id+97,on?128:0);
 command=first;
 for(row=0;row<OC_PAGE_ROWS(menu);row++){
  command=&table->row[row][0];if(command->id==76)break;
  Enable(command->id+97,on);x=command->xpos;y=command->ypos;
  if(!gstatus.opening&&menu==0&&row>=6){if(row==6)continue;y-=OC_ROW_PITCH;}
  if(!gstatus.unlocked&&menu==3&&row>=3){if(row==3)continue;y-=OC_ROW_PITCH;}
  if(row==selected)OCommandMsgSetPos(frame,command->id+97,x-1,y-1,command->arg);
  else OCommandMsgSetPos(frame,command->id+97,x,y,command->arg);
  Mode(frame,command->id+97,on);Alpha(frame,command->id+97,on?128:0);
  value=Value(menu,row,command);
  for(sub=0;sub<7;sub++){
   unsigned commandType;cell=&table->row[row][sub+1];x=cell->xpos;y=cell->ypos;
   if(!gstatus.opening&&menu==0&&row>=6)y-=OC_ROW_PITCH;
   if(!gstatus.unlocked&&menu==3&&row>=3)y-=OC_ROW_PITCH;
   commandType=cell->code.flags;
   switch((unsigned short)commandType){
   case 1:
    Enable(cell->id+97,on?(value==sub):0);OCommandMsgSetPos(frame,cell->id+97,x,y,cell->arg);
    Mode(frame,cell->id+97,on);Alpha(frame,cell->id+97,on?128:0);break;
   case 2:case 3:case 4:case 6:case 7:case 8:
    id=(cell->code.flags&0xffff)+4;ImageEnable(id,on);{int*w=ImageWidth(id);int h=oid[id].h;ImagePos(frame,id,x+oid[id].x,y+oid[id].y,*w,h);}ImageMode(frame,id,oid[id].blend);ImageAlpha(frame,id,on?128:0);break;
   case 5:case 9:
    id=(cell->code.flags & 0xffff)+4;ImageEnable(id,on);ImagePos(frame,id,x+oid[id].x,y+oid[id].y,value*8+1,oid[id].h);ImageMode(frame,id,oid[id].blend);ImageAlpha(frame,id,on?128:0);break;
   case 10:
    if(on){if(ocp->bgm!=gstatus.value[3][3]&&(unsigned int)gstatus.value[3][3]<19){
     OBGMTestKPutsEria(2);OBGMTestKPutsEria(0);ocp->text=KPuts(bgmtest_title[gstatus.value[3][3]]);ocp->bgm=gstatus.value[3][3];OBGMTestKPutsEria(1);
    }}else OBGMTestKPutsEria(2);
    id=cell->code.part.type+4;ImageEnable(id,on);{int*w=ImageWidth(id);int h=oid[id].h;ImagePos(frame,id,x+oid[id].x,y+oid[id].y,*w,h);}ImageMode(frame,id,oid[id].blend);ImageAlpha(frame,id,on?128:0);break;
   }
  }
 }
 if(shadow){if(on)OCommandKageMake(frame,&table->row[selected][0]);else ClearShadow();}
}
