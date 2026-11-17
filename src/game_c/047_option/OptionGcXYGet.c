struct Node84 {unsigned char pad0[8];int index;unsigned char pad1[80];struct Node84 *next;};
struct Entry84 {int active;struct Node84 *head;};
struct Vertex84 {unsigned short x,y;unsigned z;unsigned char pad[16];};
struct Sprite84 {unsigned char pad[32];struct Vertex84 vertex[4];};
extern unsigned char *ocp;
struct Packet84 {unsigned char data[144];};
struct Option84 {unsigned char pad[320];struct Packet84 packets[2][754];};
static __inline__ struct Sprite84 *sprite_at(unsigned char *base,int frame,int index) {return (struct Sprite84*)(((struct Option84*)base)->packets[frame][index].data+32);}
void OptionGcXYGet(int frame,int index,int *outx,int *outy,int first) {
 if(index<173) {
  unsigned char *base=ocp;
  struct Entry84 *entry=(struct Entry84*)(base+0x38eec)+index;
  int x=0,y=0;
  if(entry->active==1) {
   struct Node84 *p;
   struct Sprite84 *s;
   if(first) {
    struct Node84 *firstp=entry->head;
    s=sprite_at(base,frame,firstp->index);
    *outx=s->vertex[0].x>>4;
    *outy=s->vertex[0].y>>4;
    return;
   }
   for(p=entry->head;p;p=p->next) {
    s=sprite_at(base,frame,p->index);
    x=s->vertex[1].x>>4;y=s->vertex[1].y>>4;
   }
   if(index>=6) {
    if(index<10) {
     p=((struct Entry84*)(base+0x38f2c))->head;
     s=sprite_at(base,frame,p->index);
     x=s->vertex[1].x>>4;y=s->vertex[1].y>>4;
    } else if(index<14) {
     p=((struct Entry84*)(base+0x38f4c))->head;
     s=sprite_at(base,frame,p->index);
     x=s->vertex[1].x>>4;y=s->vertex[1].y>>4;
    }
   }
   *outx=x;*outy=y;
  } else {*outx=0;*outy=0;}
 }
}
