#define OC_REGION_ONLY
#include "047_option.h"
#include "003_system.h"

typedef struct OptionCommand {
    int count, id, arg, y, xpos, ypos;
    unsigned short type, special;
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
    int px, py;

    ocp->lists[3].flags = enabled;
    if (!enabled)
        return;
#if DW2_PLATFORM == DW2_PLATFORM_PC
    id = OC_PAGE_PTR(OptionMenuView, ocp->menu)->rows[ocp->selected][0].id;
#else
    id = ost[ocp->menu].rows[ocp->selected][0].id;
#endif
#if DW2_PLATFORM == DW2_PLATFORM_PC
    if (id == 76)   /* the PC build's rows have texts after the table's end mark (pc_option_rows.h) */
#else
    if (id >= 76)
#endif
        return;
    OptionGcXYGet(frame, id + 97, &position.x, &position.y, 1);
    sprite = &ocp->packets[frame][3].sprite;
    px = oid[3].x0 + position.x - 28;
    py = oid[3].y0 / gResV_div + position.y;
    sprite->vertex[0].z = 0;
    sprite->vertex[0].x = px << 4;
    sprite->vertex[0].y = py << 4;
    px = oid[3].x1 + position.x - 28;
    py = oid[3].y1 / gResV_div + position.y;
    sprite->vertex[1].z = 0;
    sprite->vertex[1].x = px << 4;
    sprite->vertex[1].y = py << 4;
    px = oid[3].x0 + position.x - 28;
    py = oid[3].y1 / gResV_div + position.y;
    sprite->vertex[2].z = 0;
    sprite->vertex[2].x = px << 4;
    sprite->vertex[2].y = py << 4;
    px = oid[3].x2 + position.x - 28;
    py = oid[3].y2 / gResV_div + position.y;
    sprite->vertex[3].z = 0;
    sprite->vertex[3].x = px << 4;
    sprite->vertex[3].y = py << 4;
}

#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: the same cursor at a place of the caller's (the rows of the MODIFICATIONS screen are text windows, not rows
   of the table: port/include/pc_mods_menu.h). x and y are where a row's text begins. */
void PcOptionCsr1At(int frame, int enabled, int x, int y)
{
    OptionSprite *sprite;
    int k;
    static const unsigned char corner[4][2] = { { 0, 0 }, { 1, 1 }, { 0, 1 }, { 2, 2 } };

    ocp->lists[3].flags = enabled;
    if (!enabled)
        return;
    sprite = &ocp->packets[frame][3].sprite;
    for (k = 0; k < 4; k++) {
        int cx = corner[k][0] == 0 ? oid[3].x0 : corner[k][0] == 1 ? oid[3].x1 : oid[3].x2;
        int cy = corner[k][1] == 0 ? oid[3].y0 : corner[k][1] == 1 ? oid[3].y1 : oid[3].y2;
        sprite->vertex[k].z = 0;
        sprite->vertex[k].x = (gScreenX + cx + x - 28) << 4;       /* (as OptionCsr23FreePut places the arrows) */
        sprite->vertex[k].y = (gScreenY + cy / gResV_div + y / gResV_div) << 4;
    }
}
#endif
