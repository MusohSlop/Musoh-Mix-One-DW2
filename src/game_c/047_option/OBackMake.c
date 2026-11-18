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
    union {
        struct { int tint, x, y, width, height, u, v, uw, vh; } sprite;
        struct { int red, green, blue, x0, y0, x1, y1, x2, y2; } cursor;
        struct { int tint, x, y, width, height, red, green, blue, unused; } panel;
    } data;
} Image;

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

static inline void RGB(Vertex *vertex, int red, int green, int blue)
{
    vertex->color = (u64)red | ((u64)green << 8) | ((u64)blue << 16)
                  | ((u64)128 << 24) | ((u64)1 << 32);
}

static inline void SetColors(Quad *quad, int red, int green, int blue)
{
    RGB(&quad->v[0], red, green, blue);
    RGB(&quad->v[1], red, green, blue);
    RGB(&quad->v[2], red, green, blue);
    RGB(&quad->v[3], red, green, blue);
}

static inline void XY(Vertex *vertex, int y, int x)
{
    vertex->z = 0;
    vertex->x = (unsigned)x << 4;
    vertex->y = (unsigned)y << 4;
}

static inline void UV(Quad *quad, unsigned left, unsigned top,
                      unsigned right, unsigned bottom)
{
    quad->v[0].u = quad->v[2].u = left << 4;
    quad->v[0].v = quad->v[1].v = top << 4;
    quad->v[1].u = quad->v[3].u = right << 4;
    quad->v[2].v = quad->v[3].v = bottom << 4;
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
    quad = &packet->quad;
    packet->tag[0] = VGT_TAG[0];
    packet->header[1] = 0;
    packet->header[2] = 0;
    packet->header[0] = 0x11000000;
    packet->header[3] = 0x50000008;
    packet->tag[1] = VGT_TAG[1];
    quad->texture = OTexGet(id, 2);
    image = &oid[id];
    /* Triangle strip, Gouraud shading, fixed UVs, draw context 2. */
    quad->primitive = 4ULL | (1ULL << 3) | ((u64)oid[id].textured << 4)
                    | ((u64)oid[id].blend << 6) | (1ULL << 8) | (1ULL << 9);

    switch (id) {
    case 3 ... 5:
        SetColors(quad, oid[id].data.cursor.red, oid[id].data.cursor.green,
                  oid[id].data.cursor.blue);
        break;
    case 14 ... 38:
        SetColors(quad, oid[id].data.panel.red, oid[id].data.panel.green,
                  oid[id].data.panel.blue);
        break;
    case 0 ... 2:
    case 6 ... 13:
    case 39 ... 95:
    default:
        SetColors(quad, oid[id].data.sprite.tint, oid[id].data.sprite.tint,
                  oid[id].data.sprite.tint);
        break;
    }

    if (id < 6 && id >= 3) {
        XY(&quad->v[0], gScreenY + image->data.cursor.y0 / gResV_div,
           gScreenX + image->data.cursor.x0);
        XY(&quad->v[1], gScreenY + image->data.cursor.y1 / gResV_div,
           gScreenX + image->data.cursor.x1);
        XY(&quad->v[2], gScreenY + image->data.cursor.y1 / gResV_div,
           gScreenX + image->data.cursor.x0);
        XY(&quad->v[3], gScreenY + image->data.cursor.y2 / gResV_div,
           gScreenX + image->data.cursor.x1);
    } else {
        int x = gScreenX + image->data.sprite.x;
        int y = gScreenY + image->data.sprite.y / gResV_div;
        int width = image->data.sprite.width;
        int height = image->data.sprite.height / gResV_div;

        quad->v[0].z = 0;
        quad->v[1].z = 0;
        quad->v[2].z = 0;
        quad->v[3].x = quad->v[1].x = ((unsigned)x + width) << 4;
        quad->v[3].z = 0;
        quad->v[2].x = quad->v[0].x = (unsigned)x << 4;
        quad->v[1].y = quad->v[0].y = (unsigned)y << 4;
        quad->v[3].y = quad->v[2].y = ((unsigned)y + height) << 4;
    }

    switch (id) {
    case 3 ... 5:
    case 14 ... 38:
        UV(quad, 0, 0, 16, 16);
        break;
    case 40:
        UV(quad, (unsigned)oid[id].data.sprite.u + oid[id].data.sprite.uw,
           oid[id].data.sprite.v, oid[id].data.sprite.u,
           (unsigned)oid[id].data.sprite.v + oid[id].data.sprite.vh);
        break;
    case 41:
        UV(quad, oid[id].data.sprite.u, (unsigned)oid[id].data.sprite.v + oid[id].data.sprite.vh,
           (unsigned)oid[id].data.sprite.u + oid[id].data.sprite.uw, oid[id].data.sprite.v);
        break;
    case 42:
        UV(quad, (unsigned)oid[id].data.sprite.u + oid[id].data.sprite.uw,
           (unsigned)oid[id].data.sprite.v + oid[id].data.sprite.vh,
           oid[id].data.sprite.u, oid[id].data.sprite.v);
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
        UV(quad, image->data.sprite.u, image->data.sprite.v,
           (unsigned)image->data.sprite.u + image->data.sprite.uw,
           (unsigned)image->data.sprite.v + image->data.sprite.vh);
        break;
    }
}
