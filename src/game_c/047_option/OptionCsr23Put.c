#define OC_REGION_ONLY
#include "047_option.h"
#include "003_system.h"

typedef struct OptionCommand {
    int count, id, arg, y, xpos, ypos;
    union {
        struct { unsigned short type, special; } half;
        unsigned int value;
    } info;
} OptionCommand;

typedef struct OptionMenu {
    OptionCommand title;
    OptionCommand rows[8][8];
} OptionMenu;
#if DW2_PLATFORM == DW2_PLATFORM_PC
typedef struct OptionMenuPc { OptionCommand title; OptionCommand rows[9][8]; } OptionMenuPc;   /* (047_option.h, OC_PAGE_PTR) */
#define OptionMenuView OptionMenuPc
#else
#define OptionMenuView OptionMenu
#endif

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
    OptionPacket packets[2][OC_PACKETS];
    unsigned char gap[0x38d7c - 0x35180];
    int menu;
    int next_menu;
    int selected;
    unsigned char tail[(0x38eec + OC_GROW) - 0x38d88];
    OptionMessageList lists[OC_LISTS];
} OptionWork;

typedef struct OptionStatus {
    int selection[8][8];
    unsigned char rest[0x1fa0 - 0x100];
} OptionStatus;

typedef struct CursorImage {
    unsigned char prefix[20];
    int x0, y0, x1, y1, x2, y2;
} CursorImage;

typedef struct CursorPoint {
    int x, y;
} CursorPoint;

extern OptionMenu ost[8];
extern OptionWork *ocp;
extern CursorImage oid[96];
extern OptionStatus gstatus;
extern void OptionGcXYGet(int frame, int index, int *outx, int *outy, int first);

static inline int OffsetX(int x, unsigned int side)
{
    return side ? x + 8 : x - 28;
}

void OptionCsr23Put(int frame, int enabled)
{
    CursorPoint position;
    int id = 0;
    unsigned int i;
    OptionCommand *command;
    unsigned int type;
    int eligible;

    ocp->lists[4].flags = enabled;
    ocp->lists[5].flags = enabled;
    if (enabled) {
        command = &OC_PAGE_PTR(OptionMenuView, ocp->menu)->rows[ocp->selected][0];
        type = command->info.half.type;
        eligible = 0;
        if (type < 5)
            eligible = type >= 2;
        if (eligible) {
            int selection = gstatus.selection[ocp->menu][ocp->selected];

            switch (type) {
            case 2:
                id = command[selection + 1].id + 97;
                break;
            case 3:
            case 4:
                id = command[1].info.value + 4;
                break;
            }
            for (i = 0; i < 2; i++) {
                OptionSprite *sprite;
                int px, py;

                OptionGcXYGet(frame, id, &position.x, &position.y, i == 0);
#if DW2_REGION >= DW2_REGION_FR
                if (command->info.half.type == 4)
                    position.y += 6;   /* FR/DE: the type-4 cursor sits 6 lower */
#endif
                sprite = &ocp->packets[frame][i + 4].sprite;
                { int x = oid[i + 4].x0 + position.x; px = i ? x + 8 : x - 28; }
                py = oid[i + 4].y0 / gResV_div + position.y - 2;
                sprite->vertex[0].z = 0;
                sprite->vertex[0].x = px << 4;
                sprite->vertex[0].y = py << 4;
                { int x = oid[i + 4].x1 + position.x; px = i ? x + 8 : x - 28; }
                py = oid[i + 4].y1 / gResV_div + position.y - 2;
                sprite->vertex[1].z = 0;
                sprite->vertex[1].x = px << 4;
                sprite->vertex[1].y = py << 4;
                { int x = oid[i + 4].x0 + position.x; px = i ? x + 8 : x - 28; }
                py = oid[i + 4].y1 / gResV_div + position.y - 2;
                sprite->vertex[2].z = 0;
                sprite->vertex[2].x = px << 4;
                sprite->vertex[2].y = py << 4;
                { int x = oid[i + 4].x2 + position.x; px = i ? x + 8 : x - 28; }
                py = oid[i + 4].y2 / gResV_div + position.y - 2;
                sprite->vertex[3].z = 0;
                sprite->vertex[3].x = px << 4;
                sprite->vertex[3].y = py << 4;
            }
        } else {
            ocp->lists[4].flags = 0;
            ocp->lists[5].flags = 0;
        }
    }
}
