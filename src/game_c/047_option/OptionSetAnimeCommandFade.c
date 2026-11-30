#define OC_REGION_ONLY
#include "047_option.h"
#if DW2_REGION >= DW2_REGION_EU
#define OC_POOL_COUNT 30   /* messages in the shadow pool from OC_POOL_SPLIT */
#else
#define OC_POOL_COUNT 18
#endif
enum {
    MENU_COUNT = 8,
    MENU_ROW_COUNT = 8,
    ROW_OPTION_COUNT = 7,
    END_COMMAND = 76,
    LABEL_ID_OFFSET = 97,
    STYLE_ID_OFFSET = 4,
    FADE_OUT = 1,
    FADE_FRAMES = OC_FR(16),
    NO_TEXT_HANDLE = OC_NO_TEXT,
    SHADOW_LIST_INDEX = 96,
    SHADOW_MESSAGE_COUNT = OC_POOL_COUNT
};

typedef struct OptionCommand {
    unsigned int count;
    int id, x, y, width, height;
    unsigned short type, special;
} OptionCommand;

typedef struct OptionRow {
    OptionCommand label, items[ROW_OPTION_COUNT];
} OptionRow;

typedef struct OptionMenu {
    OptionCommand title;
    OptionRow rows[MENU_ROW_COUNT];
} OptionMenu;
#if DW2_PLATFORM == DW2_PLATFORM_PC
typedef struct OptionMenuPc { OptionCommand title; OptionRow rows[9]; } OptionMenuPc;   /* (047_option.h, OC_PAGE_PTR) */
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
    int active;
    OptionMessage *head;
} OptionMessageList;

typedef struct OptionBgmTitle {
    int track, handle;
} OptionBgmTitle;

typedef struct OptionWork {
    unsigned char prefix[OC_OFS(0x38db0)];
    OptionBgmTitle bgm_title;
    unsigned char gap[(0x38eec + OC_GROW) - 0x38db8];
    OptionMessageList list[OC_LISTS];
    OptionMessage pool[OC_PACKETS];
} OptionWork;

typedef struct OptionStatus {
    unsigned int selection[MENU_COUNT][MENU_ROW_COUNT];
    unsigned char rest[0x1fa0 - 0x100];
} OptionStatus;

extern OptionMenu ost[MENU_COUNT];
extern OptionStatus gstatus;
extern OptionWork *ocp;
extern void OCommandMsgSetAnime(int frame, int id, int type, int x0, int y0, int x1, int y1);
extern void KPutsFade(unsigned int id, int on, int time);

static __inline__ unsigned int Selected(int menu, unsigned int row, OptionCommand *command)
{
    int eligible;
    unsigned int type;

    if (menu >= MENU_COUNT)
        return 0;
    if (row >= MENU_ROW_COUNT)
        return 0;
    eligible = 0;
    type = command->type;
    switch (type) {
    case 2:
    case 3:
    case 4:
        eligible = 1;
        break;
    }
    if (eligible)
        return gstatus.selection[menu][row];
    return 0;
}

static __inline__ void ClearMessages(void)
{
    OptionMessage *message = &ocp->pool[SHADOW_LIST_INDEX];
    OptionMessageList *list = &ocp->list[SHADOW_LIST_INDEX];
    int i;

    list->active = 0;
    list->head = 0;
    for (i = SHADOW_MESSAGE_COUNT - 1; i >= 0; i--, message++) {
        message->active = 0;
        message->style = 0;
        message->next = 0;
    }
}

void OptionSetAnimeCommandFade(int frame, int type, int menu, int selected_message)
{
    OptionMenuView *data;
    OptionCommand *command;
    unsigned int row, item;
    unsigned int selection;
    OptionCommand *cmd;
    if (menu >= MENU_COUNT)
        return;
    data = OC_PAGE_PTR(OptionMenuView, menu);
    OCommandMsgSetAnime(frame, data->title.id + LABEL_ID_OFFSET, type, selected_message, 0, 0, 0);
    for (row = 0; row < OC_PAGE_ROWS(menu) && (command = &data->rows[row].label)->id != END_COMMAND; row++) {
        OCommandMsgSetAnime(frame, command->id + LABEL_ID_OFFSET, type, selected_message, 0, 0, 0);
        selection = Selected(menu, row, command);
        for (item = 0; item < ROW_OPTION_COUNT;) {
            cmd = &data->rows[row].items[item];
            switch ((unsigned int)cmd->type) {
            default: item++; continue;
            case 1:
                if (selection != item) { item++; continue; }
                OCommandMsgSetAnime(frame, cmd->id + LABEL_ID_OFFSET, type, selected_message, 0, 0, 0);
                break;
            case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
                OCommandMsgSetAnime(frame, cmd->type + STYLE_ID_OFFSET, type, 0, 0, 0, 0); break;
            case 10: {
                int handle = ocp->bgm_title.handle;
                if ((unsigned int)handle < NO_TEXT_HANDLE)
                    KPutsFade(handle, type == FADE_OUT, FADE_FRAMES);
                OCommandMsgSetAnime(frame, cmd->type + STYLE_ID_OFFSET, type, 0, 0, 0, 0);
                break;
            }
            }
            item++;
        }
    }
    ClearMessages();
}
