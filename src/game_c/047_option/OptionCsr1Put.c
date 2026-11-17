#include "003_system.h"

typedef struct OptionCommand {
    int count, id, arg, y, xpos, ypos;
    unsigned short type, special;
} OptionCommand;

typedef struct OptionMenu {
    OptionCommand title;
    OptionCommand rows[8][8];
} OptionMenu;

typedef struct OptionAnimation {
    int active, type, data[8];
} OptionAnimation;

typedef struct OptionMessage {
    int active, style, packet;
    OptionAnimation animation[2];
    struct OptionMessage *next;
} OptionMessage;

typedef struct OptionMessageList {
    int flags;
    OptionMessage *head;
} OptionMessageList;

typedef struct OptionVertex {
    u64 rgba, uv;
    unsigned short x, y;
    unsigned int z;
} OptionVertex;

typedef struct OptionSprite {
    u64 texture, primitive;
    OptionVertex vertex[4];
} OptionSprite;

typedef struct OptionPacket {
    unsigned char header[32];
    OptionSprite sprite;
} OptionPacket;

typedef struct OptionWork {
    unsigned char header[0x140];
    OptionPacket packets[2][754];
    unsigned char gap[0x38d7c - 0x35180];
    int menu;
    int next_menu;
    int selected;
    unsigned char tail[0x38eec - 0x38d88];
    OptionMessageList lists[173];
} OptionWork;

typedef struct CursorImage {
    unsigned char prefix[20];
    int x0, y0, x1, y1, x2, y2;
} CursorImage;

extern OptionMenu ost[8];
extern OptionWork *ocp;
extern CursorImage oid[96];
extern void OptionGcXYGet(int frame, int index, int *outx, int *outy, int first);

typedef struct CursorPoint {
    int x, y;
} CursorPoint;

void OptionCsr1Put(int frame, int enabled)
{
    CursorPoint position;
    int id;
    OptionSprite *sprite;

    ocp->lists[3].flags = enabled;
    if (!enabled)
        return;
    id = ost[ocp->menu].rows[ocp->selected][0].id;
    if (id >= 76)
        return;
    OptionGcXYGet(frame, id + 97, &position.x, &position.y, 1);
    sprite = &ocp->packets[frame][3].sprite;
    {
        int scaled_y = oid[3].y0 / gResV_div;
        int fixed_x = (oid[3].x0 + position.x - 28) << 4;
        sprite->vertex[0].z = 0;
        sprite->vertex[0].x = fixed_x;
        sprite->vertex[0].y = (scaled_y + position.y) << 4;
    }
    {
        int scaled_y = oid[3].y1 / gResV_div;
        int fixed_x = (oid[3].x1 + position.x - 28) << 4;
        sprite->vertex[1].z = 0;
        sprite->vertex[1].x = fixed_x;
        sprite->vertex[1].y = (scaled_y + position.y) << 4;
    }
    {
        int scaled_y = oid[3].y1 / gResV_div;
        int fixed_x = (oid[3].x0 + position.x - 28) << 4;
        sprite->vertex[2].z = 0;
        sprite->vertex[2].x = fixed_x;
        sprite->vertex[2].y = (scaled_y + position.y) << 4;
    }
    {
        int scaled_y = oid[3].y2 / gResV_div;
        int fixed_x = (oid[3].x2 + position.x - 28) << 4;
        sprite->vertex[3].z = 0;
        sprite->vertex[3].x = fixed_x;
        sprite->vertex[3].y = (scaled_y + position.y) << 4;
    }
}
