#define OC_REGION_ONLY
#include "047_option.h"
#include "044_kanji.h"
#include "069_setprim.h"

typedef struct OptionAnimation {
    int active, type, data[8];
} OptionAnimation;

typedef struct OptionMessage {
    int active, style, packet;
    OptionAnimation animation[2];
    struct OptionMessage *next;
} OptionMessage;

typedef struct OptionMessageList {
    int enabled;
    OptionMessage *head;
} OptionMessageList;

typedef struct OptionSprite {
    u64 texture, primitive;
    GsprmGourTexVtx vertex[4];
} OptionSprite;

typedef struct OptionPacket {
    unsigned char header[32];
    OptionSprite sprite;
} OptionPacket;

typedef struct LineVertex {
    u64 rgbaq;
    unsigned short x, y;
    unsigned int z;
} LineVertex;

typedef struct LinePacket {
    unsigned int vif[4];
    u64 tag[2];
    u64 primitive;
    LineVertex vertex[5];
    u64 padding;
} LinePacket;

typedef struct OptionWork {
    unsigned char header[0x140];
    OptionPacket packets[2][OC_PACKETS];
    LinePacket lines[2][24];
    unsigned char gap0[OC_OFS(0x38d70)-OC_OFS(0x36980)];
    int ended;
    unsigned int ticks;
    int previous_menu, menu, pending;
    unsigned int selected;
    unsigned char gap1[OC_OFS(0x38ea4 + OC_GROW)-OC_OFS(0x38d88)];
    unsigned int mode, group;
    int pad38eac;
    unsigned int position;
    int character, timer;
    unsigned char gap2[OC_OFS(0x38eec + OC_GROW)-OC_OFS(0x38ebc + OC_GROW)];
    OptionMessageList lists[OC_LISTS];
    unsigned char gap3[OC_OFS(0x4af14 + OC_GROW)-OC_OFS(0x39454 + OC_GROW)];
    int effect[24];
} OptionWork;

typedef struct PortraitImage {
    int textured, blend, unused;
    int x, y, width, height;
    int u, v, uv_width, uv_height;
} PortraitImage;

typedef struct OptionCommand {
    int count, id, arg, y, xpos, ypos;
    unsigned short type, special;
} OptionCommand;

typedef struct OptionMenu {
    OptionCommand title;
    OptionCommand row[8][8];
} OptionMenu;

typedef struct OptionStatus {
    unsigned char prefix[0x1e1c];
    int unlocked, opening;
    unsigned char rest[0x1fa0 - 0x1e24];
} OptionStatus;

extern OptionWork *ocp;
extern PortraitImage oid[96];
extern OptionMenu ost[8];
extern OptionStatus gstatus;
extern void Ls5MakeRGB(int,unsigned,int),OptionOpEdSelKaoPut(int),OptionOpEdExtKaoFade(int),OptionOpEdKPuts(int),OCommandMsgOnOff(int,int,int,int,int),OCommandMsgSetPos(int,int,int,int,int);
static __inline__ u64 Color630(u64 r,u64 g,u64 b,u64 a,u64 q){return r|(g<<8)|(b<<16)|(a<<24)|(q<<32);}
static inline LinePacket *GetLine(int frame, int index)
{
    return (LinePacket *)((char *)ocp + (frame * 0xc00 + OC_OFS(0x35180))) + index;
}
static __inline__ void Pulse630(int frame,unsigned index,int r0,int g0,int b0,int r1,int g1,int b1){
 if(index<16){LinePacket *p=GetLine(frame,index);int n=ocp->ticks%160;int part=n<=80?n:160-n;int rest=80-part;int r,g,b;u64 color;
 r=Kajyuu(r0,rest,r1,part);g=Kajyuu(g0,rest,g1,part);b=Kajyuu(b0,rest,b1,part);
 color=Color630(r,g,b,128,1);
 p->vertex[4].rgbaq=p->vertex[3].rgbaq=p->vertex[2].rgbaq=p->vertex[1].rgbaq=p->vertex[0].rgbaq=color;
 }
}
static inline void FirstPoint(LinePacket*p,int y,int x){p->vertex[4].x=p->vertex[0].x=x<<4;p->vertex[4].y=p->vertex[0].y=y<<4;p->vertex[0].z=65535;p->vertex[4].z=65535;}
static inline void Position630(int frame,int index,int x,int y,int width,int height){
 LinePacket *p=GetLine(frame,index);
 int right=x+width,bottom=y+height;
 int screen_x, elevation, screen_y;
 screen_x = gScreenX + x;
 elevation = y / gResV_div;
 screen_y = gScreenY + elevation;
 FirstPoint(p, screen_y, screen_x);
 screen_x = gScreenX + right;
 elevation = y / gResV_div;
 screen_y = gScreenY + elevation;
 p->vertex[1].x = screen_x << 4;
 p->vertex[1].y = screen_y << 4;
 p->vertex[1].z = 65535;
 screen_x = gScreenX + right;
 elevation = bottom / gResV_div;
 screen_y = gScreenY + elevation;
 p->vertex[2].x = screen_x << 4;
 p->vertex[2].y = screen_y << 4;
 p->vertex[2].z = 65535;
 screen_x = gScreenX + x;
 elevation = bottom / gResV_div;
 screen_y = gScreenY + elevation;
 p->vertex[3].x = screen_x << 4;
 p->vertex[3].y = screen_y << 4;
 p->vertex[3].z = 65535;
}
static __inline__ void Enable630(int id,int on){
 if(id>=OC_LISTS)return;
 if(!gstatus.opening&&id==104){ocp->lists[id].enabled=0;return;}
 if(!gstatus.unlocked&&(id==14||id==126)){ocp->lists[id].enabled=0;return;}
 ocp->lists[id].enabled=on;
}
static inline OptionPacket *GetPacket(int frame,int packet){return (OptionPacket *)((char *)ocp+(frame*OC_FRAME_SIZE+0x140))+packet;}
static inline void SetMode(int frame,int id,int mode){if(id<OC_LISTS){OptionMessage *node=ocp->lists[id].head;while(node){OptionPacket *p=GetPacket(frame,node->packet);p->sprite.primitive=mode;node=node->next;}}}
static inline void SetAlpha(int frame,int id,u64 alpha){
 OptionMessage *node;
 if(id>=OC_LISTS)return;
 node=ocp->lists[id].head;
 while(node){
  OptionSprite *p=&GetPacket(frame,node->packet)->sprite;
  u64 a=p->vertex[0].rgbaq,b=p->vertex[1].rgbaq,c=p->vertex[2].rgbaq,d=p->vertex[3].rgbaq;
  a=(a&0xffffffff00ffffffULL)|(alpha<<24);b=(b&0xffffffff00ffffffULL)|(alpha<<24);
  c=(c&0xffffffff00ffffffULL)|(alpha<<24);d=(d&0xffffffff00ffffffULL)|(alpha<<24);
  p->vertex[0].rgbaq=a;p->vertex[1].rgbaq=b;p->vertex[2].rgbaq=c;p->vertex[3].rgbaq=d;
  node=node->next;
 }
}

void OptionOpEdCommonPut(int frame){
 int i,x,y;OptionCommand *command;
 for(i=3;i<14;i++){
  if(ocp->group==i-3)Pulse630(frame,i,128,0,0,255,0,255);
  else Ls5MakeRGB(frame,i,0);
 }
 if(ocp->group==10){ocp->effect[15]=0;ocp->effect[14]=0;}
 else {
  if(ocp->mode){ocp->effect[15]=1;Pulse630(frame,15,128,128,128,255,255,255);}
  else ocp->effect[15]=0;
  y=oid[ocp->position+72].y;x=oid[ocp->position+72].x;Position630(frame,15,x,y,32,32);
  if(ocp->mode>=2){ocp->effect[14]=1;Pulse630(frame,14,128,128,128,255,255,255);}
  else ocp->effect[14]=0;
  y=oid[ocp->character+44].y-2;x=oid[ocp->character+44].x-1;Position630(frame,14,x,y,34,36);
 }
 OptionOpEdSelKaoPut(frame);OptionOpEdExtKaoFade(frame);
 for(i=62;i<73;i++){
  if(i-62==ocp->group)Enable630(i+97,1);else Enable630(i+97,0);
 }
 OptionOpEdKPuts(1);
 command=&ost[7].row[0][0];OCommandMsgOnOff(frame,ocp->menu,ocp->selected,0,1);
 Enable630(command->id+97,1);
 OCommandMsgSetPos(frame,command->id+97,16,20,2);
 SetMode(frame,command->id+97,796);
 SetAlpha(frame,command->id+97,128);
}
