#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long u64;

typedef struct ImageInfo {
    int textured;
    int fields[6];
    int u, v, width, height;
} ImageInfo;

typedef struct Animation {
    int active, type, data[8];
} Animation;

typedef struct Message {
    int active, style, packet;
    Animation animation[2];
    struct Message *next;
} Message;

typedef struct List {
    int active;
    Message *head;
} List;

typedef struct Vertex {
    u64 rgba, uv;
    unsigned short x, y;
    unsigned int z;
} Vertex;

typedef struct Sprite {
    u64 texture, primitive;
    Vertex vertex[4];
} Sprite;

typedef struct Packet {
    char header[32];
    Sprite sprite;
} Packet;

typedef struct Option {
    char header[320];
    Packet packets[2][OC_PACKETS];
    char gap[(0x38eb0 + OC_GROW) - 0x35180];
    unsigned int position;
    char tail[(0x38eec + OC_GROW) - (0x38eb4 + OC_GROW)];
    List lists[OC_LISTS];
} Option;

extern Option *ocp;
extern ImageInfo oid[96];
extern int oe_extinpmap[28];

#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((u64)(prim) | ((u64)(iip) << 3) | ((u64)(tme) << 4) | \
     ((u64)(fge) << 5) | ((u64)(abe) << 6) | ((u64)(aa1) << 7) | \
     ((u64)(fst) << 8) | ((u64)(ctxt) << 9) | ((u64)(fix) << 10))

void OptionOpEdExtKaoFade(int frame)
{
    Option *option = ocp;
    unsigned int position = option->position;
    Packet *base = option->packets[frame];
    int faded = position == 18 ? 32 : 128;
    int selected = position == 18;
    int i;

    for (i = 44; i < 72; i++) {
        Message *message = option->lists[i].head;
        int entry = oe_extinpmap[i - 44];
        Sprite *sprite = &base[message->packet].sprite;
        int textured = oid[i].textured;
        int alpha = entry ? 128 : faded;
        int blend = entry ? 0 : selected;
        u64 primitive = SCE_GS_SET_PRIM(4, 1, textured, 0, blend, 0, 1, 1, 0);
        /* The packed alpha is shifted as a word and sign-extended. */
        u64 bits = (int)((unsigned int)alpha << 24);
        sprite->primitive = primitive;
        sprite->vertex[0].rgba = (sprite->vertex[0].rgba & 0xffffffff00ffffffULL) | bits;
        sprite->vertex[1].rgba = (sprite->vertex[1].rgba & 0xffffffff00ffffffULL) | bits;
        sprite->vertex[2].rgba = (sprite->vertex[2].rgba & 0xffffffff00ffffffULL) | bits;
        sprite->vertex[3].rgba = (sprite->vertex[3].rgba & 0xffffffff00ffffffULL) | bits;
    }
}
