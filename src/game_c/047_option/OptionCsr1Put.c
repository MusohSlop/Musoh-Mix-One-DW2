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
extern volatile int gResV_div;
extern void OptionGcXYGet(int,int,int*,int*,int);
void OptionCsr1Put(int frame, int enabled)
{
    int x, y, id;
    Quad99 *packet;

    ocp->list[3].flags = enabled;
    if (!enabled)
        return;
    id = ost[ocp->menu].rows[ocp->selected][0].id;
    if (id >= 76)
        return;
    OptionGcXYGet(frame, id + 97, &x, &y, 1);
    packet = &ocp->packet[frame][3].quad;
    {
        int scaled_y = oid[3].y0 / gResV_div;
        int fixed_x = (oid[3].x0 + x - 28) << 4;
        packet->v0.z = 0;
        packet->v0.x = fixed_x;
        packet->v0.y = (scaled_y + y) << 4;
    }
    {
        int scaled_y = oid[3].y1 / gResV_div;
        int fixed_x = (oid[3].x1 + x - 28) << 4;
        packet->v1.z = 0;
        packet->v1.x = fixed_x;
        packet->v1.y = (scaled_y + y) << 4;
    }
    {
        int scaled_y = oid[3].y1 / gResV_div;
        int fixed_x = (oid[3].x0 + x - 28) << 4;
        packet->v2.z = 0;
        packet->v2.x = fixed_x;
        packet->v2.y = (scaled_y + y) << 4;
    }
    {
        int scaled_y = oid[3].y2 / gResV_div;
        int fixed_x = (oid[3].x2 + x - 28) << 4;
        packet->v3.z = 0;
        packet->v3.x = fixed_x;
        packet->v3.y = (scaled_y + y) << 4;
    }
}
