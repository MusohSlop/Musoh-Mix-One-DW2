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
    Packet packets[2][754];
    char gap[0x38eb0 - 0x35180];
    unsigned int position;
    char tail[0x38eec - 0x38eb4];
    List lists[173];
} Option;

extern Option *ocp;
extern ImageInfo oid[96];
extern int oe_extinpmap[28];

static inline u64 MakePrim(int prim, int iip, int tme, int fge, int abe,
                           int aa1, int fst, int ctxt, int fix)
{
    return (u64)prim | ((u64)iip << 3) | ((u64)tme << 4) | ((u64)fge << 5) |
           ((u64)abe << 6) | ((u64)aa1 << 7) | ((u64)fst << 8) |
           ((u64)ctxt << 9) | ((u64)fix << 10);
}

void OptionOpEdExtKaoFade(int frame)
{
    Option *option = ocp;
    Packet *base = option->packets[frame];
    unsigned int position = option->position;
    int faded = position == 18 ? 32 : 128;
    int selected = position == 18;
    /* The head pointer follows the active flag in each list record. */
    unsigned char *head_slot = (unsigned char *)&option->lists + 44 * sizeof(List) + sizeof(int);
    ImageInfo *info = oid + 44;
    int *map = oe_extinpmap;
    int i;

    for (i = 27; i >= 0; i--) {
        Message *message = *(Message **)head_slot;
        int entry = *map++;
        Sprite *sprite = &base[message->packet].sprite;
        int textured = (info++)->textured;
        int alpha = entry ? 128 : faded;
        int blend = entry ? 0 : selected;
        u64 primitive = MakePrim(4, 1, textured, 0, blend, 0, 1, 1, 0);
        /* The packed alpha is shifted as a word and sign-extended. */
        u64 bits = (int)((unsigned int)alpha << 24);

        head_slot += sizeof(List);
        sprite->primitive = primitive;
        sprite->vertex[0].rgba = (sprite->vertex[0].rgba & 0xffffffff00ffffffULL) | bits;
        sprite->vertex[1].rgba = (sprite->vertex[1].rgba & 0xffffffff00ffffffULL) | bits;
        sprite->vertex[2].rgba = (sprite->vertex[2].rgba & 0xffffffff00ffffffULL) | bits;
        sprite->vertex[3].rgba = (sprite->vertex[3].rgba & 0xffffffff00ffffffULL) | bits;
    }
}
