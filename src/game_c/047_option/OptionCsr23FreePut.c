typedef struct Command99 {int unused,id,x,y,width,height;union {struct {unsigned short type,special;} half;unsigned int value;} info;} Command99;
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
extern volatile int gResV_div,gScreenX,gScreenY;extern int gstatus[253][8];
extern void OptionGcXYGet(int,int,int*,int*,int);
static __inline__ void SetPosition0(Quad99 *packet,int x,int y)
{packet->v0.z=0;packet->v0.x=x<<4;packet->v0.y=y<<4;}
static __inline__ void SetPosition1(Quad99 *packet,int x,int y)
{packet->v1.z=0;packet->v1.x=x<<4;packet->v1.y=y<<4;}
static __inline__ void SetPosition2(Quad99 *packet,int x,int y)
{packet->v2.z=0;packet->v2.x=x<<4;packet->v2.y=y<<4;}
static __inline__ void SetPosition3(Quad99 *packet,int x,int y)
{packet->v3.z=0;packet->v3.x=x<<4;packet->v3.y=y<<4;}
void OptionCsr23FreePut(int frame,int enabled,int x,int y,int width){
 unsigned i;Quad99*packet;
 ocp->list[4].flags=enabled;ocp->list[5].flags=enabled;
 if(enabled){
  for(i=0;i<2;i++){
   packet=&ocp->packet[frame][i+4].quad;
   SetPosition0(packet,gScreenX+oid[i+4].x0+x+(i?width:0),gScreenY+oid[i+4].y0/gResV_div+y/gResV_div);
   SetPosition1(packet,gScreenX+oid[i+4].x1+x+(i?width:0),gScreenY+oid[i+4].y1/gResV_div+y/gResV_div);
   SetPosition2(packet,gScreenX+oid[i+4].x0+x+(i?width:0),gScreenY+oid[i+4].y1/gResV_div+y/gResV_div);
   SetPosition3(packet,gScreenX+oid[i+4].x2+x+(i?width:0),gScreenY+oid[i+4].y2/gResV_div+y/gResV_div);
  }
 }
}
