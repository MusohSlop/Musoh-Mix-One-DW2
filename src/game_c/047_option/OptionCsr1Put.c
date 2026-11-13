typedef struct Command99 {int unused,id,x,y,width,height;unsigned short type,special;} Command99;
typedef struct Menu99 {Command99 title;Command99 rows[8][8];} Menu99;
extern Menu99 ost[8];
typedef struct XY99 {unsigned short x,y;unsigned int z;} XY99;
typedef struct Quad99 {char header[32];XY99 v0;char pad0[16];XY99 v1;char pad1[16];XY99 v2;char pad2[16];XY99 v3;} Quad99;
typedef struct Packet99 {char header[32];Quad99 quad;} Packet99;
typedef struct List99 {int flags;void *head;} List99;
typedef struct Option99 {char header[0x140];Packet99 packet[2][754];char gap[0x3bfc];int menu;char gap1[4];int selected;char gap2[0x164];List99 list[173];} Option99;
extern Option99 *ocp;
typedef struct Image99 {char pad[20];int x0,y0,x1,y1,x2,y2;} Image99;
extern Image99 oid[96];
extern int gResV_div;
extern void OptionGcXYGet(int,int,int*,int*,int);
static __inline__ void SetPosition0(Quad99 *packet,int x,int y)
{packet->v0.z=0;packet->v0.x=x<<4;packet->v0.y=y<<4;}
static __inline__ void SetPosition1(Quad99 *packet,int x,int y)
{packet->v1.z=0;packet->v1.x=x<<4;packet->v1.y=y<<4;}
static __inline__ void SetPosition2(Quad99 *packet,int x,int y)
{packet->v2.z=0;packet->v2.x=x<<4;packet->v2.y=y<<4;}
static __inline__ void SetPosition3(Quad99 *packet,int x,int y)
{packet->v3.z=0;packet->v3.x=x<<4;packet->v3.y=y<<4;}
void OptionCsr1Put(int frame,int enabled)
{
 int x,y,id;Quad99 *packet;
 ocp->list[3].flags=enabled;
 if(!enabled)return;
 id=ost[ocp->menu].rows[ocp->selected][0].id;
 if(id>=76)return;
 OptionGcXYGet(frame,id+97,&x,&y,1);
 packet=&ocp->packet[frame][3].quad;
 SetPosition0(packet,oid[3].x0+x-28,oid[3].y0/gResV_div+y);
 SetPosition1(packet,oid[3].x1+x-28,oid[3].y1/gResV_div+y);
 SetPosition2(packet,oid[3].x0+x-28,oid[3].y1/gResV_div+y);
 SetPosition3(packet,oid[3].x2+x-28,oid[3].y2/gResV_div+y);
}
