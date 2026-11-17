#include "003_system.h"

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
    unsigned char gap[0x38eec - 0x35180];
    OptionMessageList lists[173];
} OptionWork;

typedef struct CursorImage {
    unsigned char prefix[20];
    int x0, y0, x1, y1, x2, y2;
} CursorImage;

extern OptionWork *ocp;
extern CursorImage oid[96];

static __inline__ void SetPosition0(OptionSprite *sprite, int x, int y)
{
    sprite->vertex[0].z = 0;
    sprite->vertex[0].x = x << 4;
    sprite->vertex[0].y = y << 4;
}

static __inline__ void SetPosition1(OptionSprite *sprite, int x, int y)
{
    sprite->vertex[1].z = 0;
    sprite->vertex[1].x = x << 4;
    sprite->vertex[1].y = y << 4;
}

static __inline__ void SetPosition2(OptionSprite *sprite, int x, int y)
{
    sprite->vertex[2].z = 0;
    sprite->vertex[2].x = x << 4;
    sprite->vertex[2].y = y << 4;
}

static __inline__ void SetPosition3(OptionSprite *sprite, int x, int y)
{
    sprite->vertex[3].z = 0;
    sprite->vertex[3].x = x << 4;
    sprite->vertex[3].y = y << 4;
}

void OptionCsr23FreePut(int frame, int enabled, int x, int y, int width)
{
    unsigned int i;
    OptionSprite *sprite;

    ocp->lists[4].flags = enabled;
    ocp->lists[5].flags = enabled;
    if (enabled) {
        for (i = 0; i < 2; i++) {
            sprite = &ocp->packets[frame][i + 4].sprite;
            SetPosition0(sprite, gScreenX + oid[i + 4].x0 + x + (i ? width : 0),
                         gScreenY + oid[i + 4].y0 / gResV_div + y / gResV_div);
            SetPosition1(sprite, gScreenX + oid[i + 4].x1 + x + (i ? width : 0),
                         gScreenY + oid[i + 4].y1 / gResV_div + y / gResV_div);
            SetPosition2(sprite, gScreenX + oid[i + 4].x0 + x + (i ? width : 0),
                         gScreenY + oid[i + 4].y1 / gResV_div + y / gResV_div);
            SetPosition3(sprite, gScreenX + oid[i + 4].x2 + x + (i ? width : 0),
                         gScreenY + oid[i + 4].y2 / gResV_div + y / gResV_div);
        }
    }
}
