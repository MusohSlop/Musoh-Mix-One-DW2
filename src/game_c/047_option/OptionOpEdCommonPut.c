typedef unsigned long long u64;
typedef unsigned int u32;
typedef unsigned short u16;
struct Node630 {int flags,style,index,animation[20];struct Node630 *next;};
struct List630 {int enabled;struct Node630 *head;};
struct QuadVertex630 {u64 rgba;u16 u,v;u32 pad;u16 x,y;u32 z;};
struct Graphic630 {u64 texture,prim;struct QuadVertex630 vertex[4];};
struct Sprite630 {char header[32];struct Graphic630 graphic;};
struct LineVertex630 {u64 rgba;u16 x,y;u32 z;};
struct Line630 {char header[40];struct LineVertex630 vertex[5];char tail[8];};
struct Option630 {
 char header[320];struct Sprite630 packets[2][754];struct Line630 lines[2][24];
 char gap0[0x38d70-0x36980];int ended;unsigned ticks;int unused,menu,pending;unsigned selected;
 char gap1[0x38ea4-0x38d88];unsigned mode,group;int unused2;unsigned position;int character,timer;
 char gap2[0x38eec-0x38ebc];struct List630 lists[173];char gap3[0x4af14-0x39454];int effect[24];
};
struct Oid630 {int words[3],x,y,words2[6];};
struct Command630 {int count,id,arg,y,xpos,ypos;u16 type,special;};
struct Menu630 {struct Command630 title,row[8][8];};
extern struct Option630 *ocp;
extern struct Oid630 oid[96];extern struct Menu630 ost[8];
extern struct {char prefix[0x1e1c];int unlocked,opening;} gstatus;
extern volatile int gScreenX,gScreenY,gResV_div;
extern int Kajyuu(int,int,int,int);
extern void Ls5MakeRGB(int,unsigned,int),OptionOpEdSelKaoPut(int),OptionOpEdExtKaoFade(int),OptionOpEdKPuts(int),OCommandMsgOnOff(int,int,int,int,int),OCommandMsgSetPos(int,int,int,int,int);
static __inline__ u64 Color630(u64 r,u64 g,u64 b,u64 a,u64 q){return r|(g<<8)|(b<<16)|(a<<24)|(q<<32);}
static __inline__ void Pulse630(int frame,unsigned index,int r0,int g0,int b0,int r1,int g1,int b1){
 if(index<16){struct Line630 *p=&ocp->lines[frame][index];int n=ocp->ticks%160;int part=n<=80?n:160-n;int rest=80-part;int r,g,b;u64 color;
 r=Kajyuu(r0,rest,r1,part);g=Kajyuu(g0,rest,g1,part);b=Kajyuu(b0,rest,b1,part);
 color=Color630(r,g,b,128,1);
 p->vertex[4].rgba=p->vertex[3].rgba=p->vertex[2].rgba=p->vertex[1].rgba=p->vertex[0].rgba=color;
 }
}
static inline struct Line630 *GetLine(int frame,int index){return (struct Line630 *)((char*)ocp+(frame*0xc00+0x35180))+index;}
static inline void FirstPoint(struct Line630*p,int y,int x){p->vertex[4].x=p->vertex[0].x=x<<4;p->vertex[4].y=p->vertex[0].y=y<<4;p->vertex[0].z=65535;p->vertex[4].z=65535;}
static inline void LinePoint(struct Line630*p,int i,int y,int x){p->vertex[i].x=x<<4;p->vertex[i].y=y<<4;p->vertex[i].z=65535;}
static inline void Position630(int frame,int index,int x,int y,int width,int height){
 struct Line630 *p=GetLine(frame,index);
 int right=x+width,bottom=y+height;
 FirstPoint(p,gScreenY+y/gResV_div,gScreenX+x);
 LinePoint(p,1,gScreenY+y/gResV_div,gScreenX+right);
 LinePoint(p,2,gScreenY+bottom/gResV_div,gScreenX+right);
 LinePoint(p,3,gScreenY+bottom/gResV_div,gScreenX+x);
}
static __inline__ void Enable630(int id,int on){
 if(id>=173)return;
 if(!gstatus.opening&&id==104){ocp->lists[id].enabled=0;return;}
 if(!gstatus.unlocked&&(id==14||id==126)){ocp->lists[id].enabled=0;return;}
 ocp->lists[id].enabled=on;
}
static inline struct Sprite630 *GetPacket(int frame,int packet){return (struct Sprite630 *)((char *)ocp+(frame*0x1a820+0x140))+packet;}
static inline void SetMode(int frame,int id,int mode){if(id<173){struct Node630 *node=ocp->lists[id].head;while(node){struct Sprite630 *p=GetPacket(frame,node->index);p->graphic.prim=mode;node=node->next;}}}
static inline void SetAlpha(int frame,int id,u64 alpha){
 struct Node630 *node;
 if(id>=173)return;
 node=ocp->lists[id].head;
 while(node){
  struct Graphic630 *p=&GetPacket(frame,node->index)->graphic;
  u64 a=p->vertex[0].rgba,b=p->vertex[1].rgba,c=p->vertex[2].rgba,d=p->vertex[3].rgba;
  a=(a&0xffffffff00ffffffULL)|(alpha<<24);b=(b&0xffffffff00ffffffULL)|(alpha<<24);
  c=(c&0xffffffff00ffffffULL)|(alpha<<24);d=(d&0xffffffff00ffffffULL)|(alpha<<24);
  p->vertex[0].rgba=a;p->vertex[1].rgba=b;p->vertex[2].rgba=c;p->vertex[3].rgba=d;
  node=node->next;
 }
}

static inline struct Oid630 *GetInfo(int index){return &oid[index];}
void OptionOpEdCommonPut(int frame){
 int i,x,y;struct Command630 *command;
 for(i=3;i<14;i++){
  if(ocp->group==i-3)Pulse630(frame,i,128,0,0,255,0,255);
  else Ls5MakeRGB(frame,i,0);
 }
 if(ocp->group==10){ocp->effect[15]=0;ocp->effect[14]=0;}
 else {
  struct Oid630 *info;
  if(ocp->mode){ocp->effect[15]=1;Pulse630(frame,15,128,128,128,255,255,255);}
  else ocp->effect[15]=0;
  info=GetInfo(ocp->position+72);y=info->y;x=info->x;Position630(frame,15,x,y,32,32);
  if(ocp->mode>=2){ocp->effect[14]=1;Pulse630(frame,14,128,128,128,255,255,255);}
  else ocp->effect[14]=0;
  info=GetInfo(ocp->character+44);y=info->y-2;x=info->x-1;Position630(frame,14,x,y,34,36);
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
