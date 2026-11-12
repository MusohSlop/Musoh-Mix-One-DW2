typedef float Vector[4] __attribute__((aligned(16)));
struct Sprite {int packets[2][28];float x,y,width,height;int unused,frame;};
extern void FTOI4__7CVectorPi(Vector,int*);
void MakePacket__7CSprite(struct Sprite *s){Vector p;float halfWidth=s->width*0.5f,halfHeight=s->height*0.5f;p[0]=s->x-halfWidth;p[1]=s->y-halfHeight;p[2]=0.0f;p[3]=1.0f;FTOI4__7CVectorPi(p,s->packets[s->frame]+12);p[0]+=s->width;p[1]+=s->height;FTOI4__7CVectorPi(p,s->packets[s->frame]+24);}
