typedef struct OptionAnimation {
    int active, type, data[8];
} OptionAnimation;

typedef struct OptionMessage {
    int active, style, packet;
    OptionAnimation animation[2];
    struct OptionMessage *next;
} OptionMessage;

typedef struct OptionMessageList {
    int active;
    OptionMessage *head;
} OptionMessageList;

typedef struct OptionVertex {
    unsigned long long rgba, uv;
    unsigned short x, y;
    unsigned int z;
} OptionVertex;

typedef struct OptionSprite {
    unsigned long long texture, primitive;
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

extern OptionWork *ocp;

static __inline__ OptionSprite *sprite_at(OptionWork *base, int frame, int index)
{
    return &base->packets[frame][index].sprite;
}

void OptionGcXYGet(int frame, int index, int *outx, int *outy, int first)
{
    if (index < 173) {
        OptionWork *base = ocp;
        OptionMessageList *entry = &base->lists[index];
        int x = 0, y = 0;

        if (entry->active == 1) {
            OptionMessage *message;
            OptionSprite *sprite;

            if (first) {
                OptionMessage *head = entry->head;
                sprite = sprite_at(base, frame, head->packet);
                *outx = sprite->vertex[0].x >> 4;
                *outy = sprite->vertex[0].y >> 4;
                return;
            }
            for (message = entry->head; message; message = message->next) {
                sprite = sprite_at(base, frame, message->packet);
                x = sprite->vertex[1].x >> 4;
                y = sprite->vertex[1].y >> 4;
            }
            if (index >= 6) {
                if (index < 10) {
                    message = base->lists[8].head;
                    sprite = sprite_at(base, frame, message->packet);
                    x = sprite->vertex[1].x >> 4;
                    y = sprite->vertex[1].y >> 4;
                } else if (index < 14) {
                    message = base->lists[12].head;
                    sprite = sprite_at(base, frame, message->packet);
                    x = sprite->vertex[1].x >> 4;
                    y = sprite->vertex[1].y >> 4;
                }
            }
            *outx = x;
            *outy = y;
        } else {
            *outx = 0;
            *outy = 0;
        }
    }
}
