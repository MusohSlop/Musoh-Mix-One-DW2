typedef unsigned long long u64;
typedef struct Msg412 {int active,style,packet,animation[20];struct Msg412*next;} Msg412;
typedef struct List412 {int flags;Msg412*head;} List412;
typedef struct Vertex412 {u64 rgba,uv,xyz;} Vertex412;
typedef struct Sprite412 {u64 texture,primitive;Vertex412 vertex[4];} Sprite412;
typedef struct Packet412 {char header[32];Sprite412 sprite;} Packet412;
typedef struct Option412 {
 char header[320];
 Packet412 packets[2][754];
 char gap[0x38d70-0x35180];
 int ended;
 unsigned ticks;
 char tail[0x38eec-0x38d78];
 List412 list[173];
} Option412;
extern Option412 *ocp;
extern int Kajyuu(int,int,int,int);
static __inline__ u64 Color412(unsigned r,unsigned g,unsigned b,int a){return (u64)r|((u64)g<<8)|((u64)b<<16)|((u64)a<<24)|0x100000000ULL;}
static __inline__ int Alpha412(u64 c){return (long long)(c&0xff000000ULL)>>24;}
static inline Msg412 *ListHead(List412 *list){return list->head;}
void OptionAnimeBackElastic(int frame)
{
 Msg412 *msg=ListHead(&ocp->list[1]);
 Sprite412 *sprite = &ocp->packets[frame][msg->packet].sprite;
 unsigned color[6];
 unsigned rem,phase,pulse,r,g,b;
 if(msg->animation[0]!=1)return;
 phase=ocp->ticks%600;pulse=ocp->ticks%400;rem=phase%200;phase/=200;
 if(pulse/200)pulse=400-pulse;
 color[0]=color[1]=color[2]=color[3]=color[4]=color[5]=0;
 switch(phase){
 case 0:color[0]=32;color[1]=32;color[2]=128;color[3]=80;color[4]=32;color[5]=128;break;
 case 1:color[0]=80;color[1]=32;color[2]=128;color[3]=0;color[4]=80;color[5]=96;break;
 case 2:color[0]=0;color[1]=80;color[2]=96;color[3]=32;color[4]=32;color[5]=128;break;
 }
 r=Kajyuu(color[0],200-rem,color[3],rem);g=Kajyuu(color[1],200-rem,color[4],rem);b=Kajyuu(color[2],200-rem,color[5],rem);
 r=Kajyuu(r,200-pulse,r/5,pulse);g=Kajyuu(g,200-pulse,g/5,pulse);b=Kajyuu(b,200-pulse,b/5,pulse);
 sprite->vertex[2].rgba = Color412(r,g,b,Alpha412(sprite->vertex[2].rgba));
 sprite->vertex[3].rgba = Color412(r/2,g/2,b/2,Alpha412(sprite->vertex[3].rgba));
 r=Kajyuu(color[0],200-rem,color[3],rem);g=Kajyuu(color[1],200-rem,color[4],rem);b=Kajyuu(color[2],200-rem,color[5],rem);
 r=Kajyuu(r/5,200-pulse,r,pulse);g=Kajyuu(g/5,200-pulse,g,pulse);b=Kajyuu(b/5,200-pulse,b,pulse);
 sprite->vertex[0].rgba = Color412(r,g,b,Alpha412(sprite->vertex[0].rgba));
 sprite->vertex[1].rgba = Color412(r/2,g/2,b/2,Alpha412(sprite->vertex[1].rgba));
}
