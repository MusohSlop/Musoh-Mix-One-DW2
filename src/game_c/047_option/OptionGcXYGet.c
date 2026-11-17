struct Node84 {unsigned char pad0[8];int index;unsigned char pad1[80];struct Node84 *next;};
struct Entry84 {int active;struct Node84 *head;};
struct Vertex84 {
 unsigned long long rgba, uv;
 unsigned short x, y;
 unsigned int z;
};
struct Sprite84 {
 unsigned long long texture, primitive;
 struct Vertex84 vertex[4];
};
struct Packet84 {
 unsigned char header[32];
 struct Sprite84 sprite;
};
struct Option84 {
 unsigned char pad[320];
 struct Packet84 packets[2][754];
 unsigned char gap[0x38eec-320-2*754*144];
 struct Entry84 lists[173];
};
extern struct Option84 *ocp;

static __inline__ struct Sprite84 *sprite_at(struct Option84 *base, int frame, int index)
{
 return &base->packets[frame][index].sprite;
}
void OptionGcXYGet(int frame,int index,int *outx,int *outy,int first) {
 if(index<173) {
  struct Option84 *base=ocp;
  struct Entry84 *entry=&base->lists[index];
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
     p=base->lists[8].head;
     s=sprite_at(base,frame,p->index);
     x=s->vertex[1].x>>4;y=s->vertex[1].y>>4;
    } else if(index<14) {
     p=base->lists[12].head;
     s=sprite_at(base,frame,p->index);
     x=s->vertex[1].x>>4;y=s->vertex[1].y>>4;
    }
   }
   *outx=x;*outy=y;
  } else {*outx=0;*outy=0;}
 }
}
