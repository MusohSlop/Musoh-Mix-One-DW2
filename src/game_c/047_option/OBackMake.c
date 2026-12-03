#define OC_REGION_ONLY
#include "047_option.h"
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
    Packet packet[2][OC_PACKETS];
    char gap[0x3d6c + OC_GROW];
    OptionMessageList list[OC_LISTS];
    OptionMessage pool[OC_PACKETS];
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

#define InitDesc(id, flags_, style_) {     OptionMessage *message;     ocp->list[id].flags = (flags_);     message = ocp->list[id].head = &ocp->pool[id];     message->active = 1;     message->style = (style_);     message->next = 0; }

/* GS packet colours are expanded at each vertex, as in IYNMake. */
#define RGB(vertex, red, green, blue) \
    ((vertex)->color = (u64)(red) | ((u64)(green) << 8) | ((u64)(blue) << 16) \
                     | ((u64)128 << 24) | ((u64)1 << 32))

#define SetColors(quad, red, green, blue) ( \
    RGB(&(quad)->v[0], red, green, blue), \
    RGB(&(quad)->v[1], red, green, blue), \
    RGB(&(quad)->v[2], red, green, blue), \
    RGB(&(quad)->v[3], red, green, blue))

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
    int px, py;
    int pw, ph;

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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    quad = &packet->quad;   /* PC: no VIF quadword or GIF tag (the recorder reads the quad's words) */
#else
    packet->header[1] = 0;
    quad = &packet->quad;
    packet->header[0] = 0x11000000;
    packet->tag[0] = VGT_TAG[0];
    packet->header[2] = 0;
    packet->header[3] = 0x50000008;
    packet->tag[1] = VGT_TAG[1];
#endif
    quad->texture = OTexGet(id, 2);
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

    switch (id) {
    case 3 ... 5:
        px = gScreenX + oid[id].value[CURSOR_X0];
        py = gScreenY + oid[id].value[CURSOR_Y0] / gResV_div;
        quad->v[0].z = 0;
        quad->v[0].x = (unsigned)px << 4;
        quad->v[0].y = (unsigned)py << 4;
        px = gScreenX + oid[id].value[CURSOR_X1];
        py = gScreenY + oid[id].value[CURSOR_Y1] / gResV_div;
        quad->v[1].z = 0;
        quad->v[1].x = (unsigned)px << 4;
        quad->v[1].y = (unsigned)py << 4;
        px = gScreenX + oid[id].value[CURSOR_X0];
        py = gScreenY + oid[id].value[CURSOR_Y1] / gResV_div;
        quad->v[2].z = 0;
        quad->v[2].x = (unsigned)px << 4;
        quad->v[2].y = (unsigned)py << 4;
        px = gScreenX + oid[id].value[CURSOR_X1];
        py = gScreenY + oid[id].value[CURSOR_Y2] / gResV_div;
        quad->v[3].z = 0;
        quad->v[3].x = (unsigned)px << 4;
        quad->v[3].y = (unsigned)py << 4;
        break;
    default: {
        int height;

        px = gScreenX + oid[id].value[SPRITE_X];
        py = gScreenY + oid[id].value[SPRITE_Y] / gResV_div;
        pw = oid[id].value[SPRITE_WIDTH];
        height = oid[id].value[SPRITE_HEIGHT] / gResV_div;
        quad->v[0].x = (unsigned)px << 4;
        quad->v[0].y = (unsigned)py << 4;
        quad->v[0].z = 0;
        quad->v[1].x = ((unsigned)px + pw) << 4;
        quad->v[1].y = (unsigned)py << 4;
        quad->v[1].z = 0;
        quad->v[2].z = 0;
        quad->v[2].x = (unsigned)px << 4;
        quad->v[2].y = ((unsigned)py + height) << 4;
        quad->v[3].z = 0;
        quad->v[3].x = ((unsigned)px + pw) << 4;
        quad->v[3].y = ((unsigned)py + height) << 4;
        break;
    }
    }

    switch (id) {
    case 3 ... 5:
    case 14 ... 38:
        UV(quad, 0, 0, 16, 16);
        break;
    case 40:
        px = oid[id].value[SPRITE_U];
        py = oid[id].value[SPRITE_V];
        pw = oid[id].value[SPRITE_UW];
        ph = oid[id].value[SPRITE_VH];
        UV(quad, (unsigned)px + pw, py, px,
           (unsigned)py + ph);
        break;
    case 41:
        px = oid[id].value[SPRITE_U];
        py = oid[id].value[SPRITE_V];
        pw = oid[id].value[SPRITE_UW];
        ph = oid[id].value[SPRITE_VH];
        UV(quad, px, (unsigned)py + ph,
           (unsigned)px + pw, py);
        break;
    case 42:
        px = oid[id].value[SPRITE_U];
        py = oid[id].value[SPRITE_V];
        pw = oid[id].value[SPRITE_UW];
        ph = oid[id].value[SPRITE_VH];
        UV(quad, (unsigned)px + pw,
           (unsigned)py + ph, px, py);
        break;
    case 72 ... 95: {
        int model = gstatus.edit[id - 72];
        int portrait;

        for (portrait = 0; portrait < 28; portrait++)
            if (model == oped_char2modelno[portrait])
                break;
        if (portrait == 28)
            portrait = 0;
        px = oid[portrait + 44].value[SPRITE_U];
        py = oid[portrait + 44].value[SPRITE_V];
        pw = oid[portrait + 44].value[SPRITE_UW];
        ph = oid[portrait + 44].value[SPRITE_VH];
        UV(quad, px, py, (unsigned)px + pw,
           (unsigned)py + ph);
        break;
    }
    case 0 ... 2:
    case 6 ... 13:
    case 39:
    case 43 ... 71:
    default:
        px = oid[id].value[SPRITE_U];
        py = oid[id].value[SPRITE_V];
        pw = oid[id].value[SPRITE_UW];
        ph = oid[id].value[SPRITE_VH];
        UV(quad, px, py, (unsigned)px + pw,
           (unsigned)py + ph);
        break;
    }
}
