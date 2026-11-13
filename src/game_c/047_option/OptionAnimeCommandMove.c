struct Anim59 {int enabled,unknown,x0,y0,x1,y1,pad18,pad1c,total,time;};
struct Vertex59 {unsigned short x,y;unsigned int z;unsigned char pad[16];};
struct Packet59 {unsigned char prefix[0x20];struct Vertex59 v[4];};
extern int Kajyuu(int,int,int,int),gResV_div,gScreenX,gScreenY;
void OptionAnimeCommandMove(int frame,struct Anim59 *animation,struct Packet59 *packet) {
 int x,y,width,height;
 if(animation->time<=animation->total) {
  x=Kajyuu(animation->x0,animation->total-animation->time,animation->x1,animation->time);
  y=Kajyuu(animation->y0,animation->total-animation->time,animation->y1,animation->time);
  x=gScreenX+x;
  height=(packet->v[3].y>>4)-(packet->v[0].y>>4);
  y=gScreenY+y/gResV_div;
  width=(packet->v[3].x>>4)-(packet->v[0].x>>4);
  packet->v[0].y=y<<4;
  packet->v[1].x=(x+width)<<4;
  packet->v[1].z=packet->v[0].z;
  packet->v[0].x=x<<4;
  packet->v[1].y=y<<4;
  packet->v[3].x=(x+width)<<4;
  packet->v[2].z=packet->v[0].z;
  packet->v[2].x=x<<4;
  packet->v[2].y=(y+height)<<4;
  packet->v[3].z=packet->v[0].z;
  packet->v[3].y=(y+height)<<4;
  animation->time++;
 } else {
  y=gScreenY+animation->y1/gResV_div;
  x=gScreenX+animation->x1;
  width=(packet->v[3].x>>4)-(packet->v[0].x>>4);
  height=(packet->v[3].y>>4)-(packet->v[0].y>>4);
  packet->v[1].z=packet->v[0].z;
  packet->v[0].y=y<<4;
  packet->v[2].z=packet->v[0].z;
  packet->v[3].z=packet->v[0].z;
  packet->v[2].y=(y+height)<<4;
  packet->v[3].y=(y+height)<<4;
  packet->v[1].x=(x+width)<<4;
  packet->v[0].x=x<<4;
  packet->v[3].x=(x+width)<<4;
  packet->v[1].y=y<<4;
  packet->v[2].x=x<<4;
  animation->enabled=0;
 }
}
