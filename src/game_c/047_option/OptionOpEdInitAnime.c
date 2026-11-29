#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long u64;
struct Message640 {int active,style,packet,animation[20];struct Message640 *next;};
struct Vertex640 {u64 rgba,uv,xyz;};
struct Payload640 {u64 texture,primitive;struct Vertex640 vertex[4];};
struct Packet640 {char header[32];struct Payload640 payload;};
struct Line640 {char header[40];struct {u64 color,position;} vertex[5];char tail[8];};
struct Option640 {char header[320];struct Packet640 packets[2][OC_PACKETS];struct Line640 lines[2][24];char gap[(0x38eec + OC_GROW)-0x36980];struct {int active;struct Message640 *head;} lists[OC_LISTS];struct Message640 pool[OC_PACKETS];int visible[24];};
extern struct Option640 *ocp;
extern int Kajyuu(int,int,int,int);
static __inline__ void ApplyQuadAlpha640(struct Payload640 *p,unsigned alpha){
 u64 a=p->vertex[0].rgba,b=p->vertex[1].rgba,c=p->vertex[2].rgba,d=p->vertex[3].rgba;
 u64 bits=alpha<<24;
 a=(a&0xffffffff00ffffffULL)|bits;b=(b&0xffffffff00ffffffULL)|bits;c=(c&0xffffffff00ffffffULL)|bits;d=(d&0xffffffff00ffffffULL)|bits;
 p->vertex[0].rgba=a;p->vertex[1].rgba=b;p->vertex[2].rgba=c;p->vertex[3].rgba=d;
}
static __inline__ void FadeMessage640(int frame,int id,unsigned alpha){
 struct Message640 *node=ocp->lists[id].head;struct Option640 *base=ocp;
 if(node){struct Packet640 *packets=base->packets[frame];do{
  struct Payload640 *p=&packets[node->packet].payload;node=node->next;ApplyQuadAlpha640(p,alpha);
 }while(node);}
}
static __inline__ void FadeLine640(int frame,unsigned index,int enabled,int alpha){
 if(index<24){
  struct Line640 *p;u64 bits,a,b,c,d,e;
  ocp->visible[index]=enabled;
  p=&ocp->lines[frame][index];bits=alpha<<24;

  a=(p->vertex[0].color&0xffffffff00ffffffULL)|bits;b=(p->vertex[1].color&0xffffffff00ffffffULL)|bits;c=(p->vertex[2].color&0xffffffff00ffffffULL)|bits;d=(p->vertex[3].color&0xffffffff00ffffffULL)|bits;e=(p->vertex[4].color&0xffffffff00ffffffULL)|bits;
  p->vertex[0].color=a;p->vertex[1].color=b;p->vertex[2].color=c;p->vertex[3].color=d;p->vertex[4].color=e;
 }
}
void OptionOpEdInitAnime(int frame,int show,unsigned current,unsigned duration){
 int alpha;
 if(current>duration)current=duration;
 if(show){
  unsigned index;alpha=Kajyuu(0,duration-current,128,current);
  FadeMessage640(frame,2,alpha);
  for(index=0;index<14;index++)FadeLine640(frame,index,1,alpha);
 }else{
  alpha=Kajyuu(128,duration-current,32,current);
  FadeMessage640(frame,0,alpha);FadeMessage640(frame,1,alpha);
 }
}
