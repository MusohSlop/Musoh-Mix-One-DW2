/* Option background DMA packet construction for the Japanese executable. */
typedef unsigned long long u64;
typedef unsigned short u16;

typedef struct Vertex {
    u64 color;
    u16 u, v;
    unsigned pad;
    u16 x, y;
    unsigned z;
} Vertex;

typedef struct Quad {
    u64 texture, primitive;
    Vertex v[4];
} Quad;

typedef struct Packet {
    unsigned header[4];
    u64 tag[2];
    Quad quad;
} Packet;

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

typedef struct Option {
    char prefix[0x140];
    Packet packet[2][754];
    char gap[0x3d6c];
    OptionMessageList list[173];
    OptionMessage pool[754];
} Option;

typedef struct Image {
    int textured, blend;
    int value[9];
} Image;

/* Sprite, cursor and panel images share one nine-word parameter block. */
enum {
    SPRITE_TINT = 0, SPRITE_X, SPRITE_Y, SPRITE_WIDTH, SPRITE_HEIGHT,
    SPRITE_U, SPRITE_V, SPRITE_UW, SPRITE_VH,
    CURSOR_RED = 0, CURSOR_GREEN, CURSOR_BLUE, CURSOR_X0, CURSOR_Y0,
    CURSOR_X1, CURSOR_Y1, CURSOR_X2, CURSOR_Y2,
    PANEL_RED = 5, PANEL_GREEN, PANEL_BLUE
};

extern Option *ocp;
extern Image oid[96];
extern u64 VGT_TAG[2];
extern volatile int gScreenX, gScreenY, gResV_div;
extern struct { char prefix[0x1e34]; int edit[24]; } gstatus;
extern int oped_char2modelno[28];
extern u64 OTexGet(int id, int font);

static inline void InitDesc(int id, int flags, int style)
{
    OptionMessage *message;

    ocp->list[id].flags = flags;
    message = ocp->list[id].head = &ocp->pool[id];
    message->active = 1;
    message->style = style;
    message->next = 0;
}

/* GS packet colours are expanded at each vertex, as in IYNMake. */
#define RGB(vertex, red, green, blue) \
    ((vertex)->color = (u64)(red) | ((u64)(green) << 8) | ((u64)(blue) << 16) \
                     | ((u64)128 << 24) | ((u64)1 << 32))

#define SetColors(quad, red, green, blue) do { \
    RGB(&(quad)->v[0], red, green, blue); \
    RGB(&(quad)->v[1], red, green, blue); \
    RGB(&(quad)->v[2], red, green, blue); \
    RGB(&(quad)->v[3], red, green, blue); \
} while (0)

static inline void XY(Vertex *vertex, int y, int x)
{
    vertex->z = 0;
    vertex->x = (unsigned)x << 4;
    vertex->y = (unsigned)y << 4;
}

static inline void UV(Quad *quad, unsigned left, unsigned top,
                      unsigned right, unsigned bottom)
{
    quad->v[0].u = left << 4;
    quad->v[0].v = top << 4;
    quad->v[1].u = right << 4;
    quad->v[1].v = top << 4;
    quad->v[2].u = left << 4;
    quad->v[2].v = bottom << 4;
    quad->v[3].u = right << 4;
    quad->v[3].v = bottom << 4;
}

void OBackMake(int id)
{
    Packet *packet;
    Quad *quad;
    Image *image;

    switch (id) {
    case 0 ... 1:
        InitDesc(id, 1, 1);
        break;
    case 3 ... 14:
        InitDesc(id, 0, 1);
        break;
    case 2:
    case 15 ... 95:
        InitDesc(id, 0, 2);
        break;
    }
    packet = &ocp->packet[0][ocp->list[id].head->packet];
    packet->header[1] = 0;
    quad = &packet->quad;
    packet->header[0] = 0x11000000;
    packet->tag[0] = VGT_TAG[0];
    packet->header[2] = 0;
    packet->header[3] = 0x50000008;
    packet->tag[1] = VGT_TAG[1];
    quad->texture = OTexGet(id, 2);
    image = &oid[id];
    /* Triangle strip, Gouraud shading, fixed UVs, draw context 2. */
    quad->primitive = 4ULL | (1ULL << 3) | ((u64)oid[id].textured << 4)
                    | ((u64)oid[id].blend << 6) | (1ULL << 8) | (1ULL << 9);

    switch (id) {
    case 3 ... 5:
        SetColors(quad, oid[id].value[CURSOR_RED], oid[id].value[CURSOR_GREEN],
                  oid[id].value[CURSOR_BLUE]);
        break;
    case 14 ... 38:
        SetColors(quad, oid[id].value[PANEL_RED], oid[id].value[PANEL_GREEN],
                  oid[id].value[PANEL_BLUE]);
        break;
    case 0 ... 2:
    case 6 ... 13:
    case 39 ... 95:
    default:
        SetColors(quad, oid[id].value[SPRITE_TINT], oid[id].value[SPRITE_TINT],
                  oid[id].value[SPRITE_TINT]);
        break;
    }

    if (id < 6 && id >= 3) {
        int px0, py0, px1, py1, px2, py2, px3, py3;

        px0 = gScreenX + image->value[CURSOR_X0];
        py0 = gScreenY + image->value[CURSOR_Y0] / gResV_div;
        quad->v[0].z = 0;
        quad->v[0].x = (unsigned)px0 << 4;
        quad->v[0].y = (unsigned)py0 << 4;
        px1 = gScreenX + image->value[CURSOR_X1];
        py1 = gScreenY + image->value[CURSOR_Y1] / gResV_div;
        quad->v[1].z = 0;
        quad->v[1].y = (unsigned)py1 << 4;
        px2 = gScreenX + image->value[CURSOR_X0];
        py2 = gScreenY + image->value[CURSOR_Y1] / gResV_div;
        quad->v[2].z = 0;
        quad->v[2].x = (unsigned)px2 << 4;
        quad->v[2].y = (unsigned)py2 << 4;
        px3 = gScreenX + image->value[CURSOR_X1];
        py3 = gScreenY + image->value[CURSOR_Y2] / gResV_div;
        quad->v[3].z = 0;
        quad->v[3].x = (unsigned)px3 << 4;
        quad->v[3].y = (unsigned)py3 << 4;
        quad->v[1].x = (unsigned)px1 << 4;
    } else {
        int x = gScreenX + image->value[SPRITE_X];
        int y = gScreenY + image->value[SPRITE_Y] / gResV_div;
        int height = image->value[SPRITE_HEIGHT] / gResV_div;
        int width = image->value[SPRITE_WIDTH];

        quad->v[2].x = quad->v[0].x = (unsigned)x << 4;
        quad->v[0].z = 0;
        quad->v[1].z = 0;
        quad->v[1].y = quad->v[0].y = (unsigned)y << 4;
        quad->v[3].y = quad->v[2].y = ((unsigned)y + height) << 4;
        quad->v[3].x = quad->v[1].x = ((unsigned)x + width) << 4;
        quad->v[2].z = 0;
        quad->v[3].z = 0;
    }

    switch (id) {
    case 3 ... 5:
    case 14 ... 38:
        UV(quad, 0, 0, 16, 16);
        break;
    case 40:
        UV(quad, (unsigned)oid[id].value[SPRITE_U] + oid[id].value[SPRITE_UW],
           oid[id].value[SPRITE_V], oid[id].value[SPRITE_U],
           (unsigned)oid[id].value[SPRITE_V] + oid[id].value[SPRITE_VH]);
        break;
    case 41:
        UV(quad, oid[id].value[SPRITE_U], (unsigned)oid[id].value[SPRITE_V] + oid[id].value[SPRITE_VH],
           (unsigned)oid[id].value[SPRITE_U] + oid[id].value[SPRITE_UW], oid[id].value[SPRITE_V]);
        break;
    case 42:
        UV(quad, (unsigned)oid[id].value[SPRITE_U] + oid[id].value[SPRITE_UW],
           (unsigned)oid[id].value[SPRITE_V] + oid[id].value[SPRITE_VH],
           oid[id].value[SPRITE_U], oid[id].value[SPRITE_V]);
        break;
    case 72 ... 95: {
        int model = gstatus.edit[id - 72];
        int portrait;

        portrait = 0;
        while (model != oped_char2modelno[portrait]) {
            if (++portrait == 28)
                break;
        }
        if (portrait == 28)
            portrait = 0;
        image = &oid[portrait + 44];
        goto write_uv;
    }
    case 0 ... 2:
    case 6 ... 13:
    case 39:
    case 43 ... 71:
    default:
        image = &oid[id];
    write_uv:
        UV(quad, image->value[SPRITE_U], image->value[SPRITE_V],
           (unsigned)image->value[SPRITE_U] + image->value[SPRITE_UW],
           (unsigned)image->value[SPRITE_V] + image->value[SPRITE_VH]);
        break;
    }
}
