struct Node84 {unsigned char pad0[8];int index;unsigned char pad1[80];struct Node84 *next;};
struct Entry84 {int active;struct Node84 *head;};
struct Vertex84 {unsigned short x,y;unsigned z;unsigned char pad[16];};
struct Sprite84 {unsigned char pad[32];struct Vertex84 vertex[4];};
extern unsigned char *ocp;
void OptionGcXYGet(int frame,int index,int *outx,int *outy,int first){if(index<173){unsigned char *base=ocp;struct Entry84 *entry=(struct Entry84*)(base+0x38eec)+index;int x=0,y=0;if(entry->active==1){struct Node84 *p=entry->head;struct Sprite84*s;if(first){s=(struct Sprite84*)(base+frame*0x1a820+0x140+p->index*144+32);*outx=s->vertex[0].x>>4;*outy=s->vertex[0].y>>4;return;}for(;p;p=p->next){s=(struct Sprite84*)(base+frame*0x1a820+0x140+p->index*144+32);x=s->vertex[1].x>>4;y=s->vertex[1].y>>4;}if(index>=6){if(index<10)entry=(struct Entry84*)(base+0x38f2c);else if(index<14)entry=(struct Entry84*)(base+0x38f4c);else{*outx=x;*outy=y;return;}p=entry->head;s=(struct Sprite84*)(base+frame*0x1a820+0x140+p->index*144+32);x=s->vertex[1].x>>4;y=s->vertex[1].y>>4;}*outx=x;*outy=y;}else{*outx=0;*outy=0;}}}
