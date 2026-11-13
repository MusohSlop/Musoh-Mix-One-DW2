typedef unsigned long long u64;
typedef unsigned int u32;
typedef unsigned short u16;
struct Node630 {int flags,style,index,animation[20];struct Node630 *next;};
struct List630 {int enabled;struct Node630 *head;};
struct QuadVertex630 {u64 rgba;u16 u,v;u32 pad;u16 x,y;u32 z;};
struct Sprite630 {char header[32];u64 texture,prim;struct QuadVertex630 vertex[4];};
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
extern int gScreenX,gScreenY,gResV_div,Kajyuu(int,int,int,int);
extern void Ls5MakeRGB(int,unsigned,int),OptionOpEdSelKaoPut(int),OptionOpEdExtKaoFade(int),OptionOpEdKPuts(int),OCommandMsgOnOff(int,int,int,int,int),OCommandMsgSetPos(int,int,int,int,int);
static __inline__ u64 Color630(u64 r,u64 g,u64 b,u64 a,u64 q){return r|(g<<8)|(b<<16)|(a<<24)|(q<<32);}
static __inline__ void Pulse630(int frame,unsigned index,int r0,int g0,int b0,int r1,int g1,int b1){
 if(index<16){struct Line630 *p=&ocp->lines[frame][index];int n=ocp->ticks%160;int part=n<=80?n:160-n;int rest=80-part;int r,g,b;u64 color;
 r=Kajyuu(r0,rest,r1,part);g=Kajyuu(g0,rest,g1,part);b=Kajyuu(b0,rest,b1,part);
 color=Color630(r,g,b,128,1);
 p->vertex[4].rgba=p->vertex[3].rgba=p->vertex[2].rgba=p->vertex[1].rgba=p->vertex[0].rgba=color;
 }
}
static __inline__ void Position630(struct Line630*p,int x,int y,int width,int height){
 *(u16*)((char*)p+112)=*(u16*)((char*)p+48)=(gScreenX+x)<<4;
 *(u16*)((char*)p+114)=*(u16*)((char*)p+50)=(gScreenY+y/gResV_div)<<4;
 *(u32*)((char*)p+52)=*(u32*)((char*)p+116)=65535;
 *(u16*)((char*)p+64)=(gScreenX+x+width)<<4;*(u16*)((char*)p+66)=(gScreenY+y/gResV_div)<<4;*(u32*)((char*)p+68)=65535;
 *(u16*)((char*)p+80)=(gScreenX+x+width)<<4;*(u16*)((char*)p+82)=(gScreenY+(y+height)/gResV_div)<<4;*(u32*)((char*)p+84)=65535;
 *(u16*)((char*)p+96)=(gScreenX+x)<<4;*(u16*)((char*)p+98)=(gScreenY+(y+height)/gResV_div)<<4;*(u32*)((char*)p+100)=65535;
}
static __inline__ void Enable630(int id,int on){
 if(id>=173)return;
 if(!gstatus.opening&&id==104){ocp->lists[id].enabled=0;return;}
 if(!gstatus.unlocked&&(id==14||id==126)){ocp->lists[id].enabled=0;return;}
 ocp->lists[id].enabled=on;
}
void OptionOpEdCommonPut(int frame){
 int i,id;struct Command630 *command;
 for(i=3;i<14;i++){
  if(ocp->group==i-3)Pulse630(frame,i,128,0,0,255,0,255);
  else Ls5MakeRGB(frame,i,0);
 }
 if(ocp->group==10){ocp->effect[15]=0;ocp->effect[14]=0;}
 else {
  struct Oid630 *info;
  if(ocp->mode){ocp->effect[15]=1;Pulse630(frame,15,128,128,128,255,255,255);}
  else ocp->effect[15]=0;
  info=&oid[ocp->position+72];Position630(&ocp->lines[frame][15],info->x,info->y,32,32);
  if(ocp->mode>=2){ocp->effect[14]=1;Pulse630(frame,14,128,128,128,255,255,255);}
  else ocp->effect[14]=0;
  info=&oid[ocp->character+44];Position630(&ocp->lines[frame][14],info->x-1,info->y-2,34,36);
 }
 OptionOpEdSelKaoPut(frame);OptionOpEdExtKaoFade(frame);
 for(i=62;i<73;i++){
  if(i-62==ocp->group)Enable630(i+97,1);else Enable630(i+97,0);
 }
 OptionOpEdKPuts(1);
 command=&ost[7].row[0][0];OCommandMsgOnOff(frame,ocp->menu,ocp->selected,0,1);
 Enable630(command->id+97,1);
 OCommandMsgSetPos(frame,command->id+97,16,20,2);
 id=command->id+97;
 if(id<173){struct Node630 *node=ocp->lists[id].head;if(node){do{int index=node->index;node=node->next;ocp->packets[frame][index].prim=796;}while(node);}}
 id=command->id+97;
 if(id<173){struct Node630 *node=ocp->lists[id].head;if(node){do{struct Sprite630*p=&ocp->packets[frame][node->index];u64 a,b,c,d;node=node->next;
 a=(p->vertex[0].rgba&0xffffffff00ffffffULL)|0x80000000ULL;
 b=(p->vertex[1].rgba&0xffffffff00ffffffULL)|0x80000000ULL;
 c=(p->vertex[2].rgba&0xffffffff00ffffffULL)|0x80000000ULL;
 d=(p->vertex[3].rgba&0xffffffff00ffffffULL)|0x80000000ULL;
 p->vertex[3].rgba=d;p->vertex[0].rgba=a;p->vertex[1].rgba=b;p->vertex[2].rgba=c;
 }while(node);}}
}
