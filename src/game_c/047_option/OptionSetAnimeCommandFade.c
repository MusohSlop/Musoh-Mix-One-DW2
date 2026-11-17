typedef struct OptionCommand {
    int count, id, arg, y, xpos, ypos;
    unsigned short type, special;
} OptionCommand;

typedef struct OptionMenu {
    OptionCommand title;
    OptionCommand rows[8][8];
} OptionMenu;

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

typedef struct OptionWork {
    unsigned char prefix[0x38db0];
    int bgm_track;
    unsigned int bgm_text;
    unsigned char gap[0x38eec - 0x38db8];
    OptionMessageList list[173];
    OptionMessage pool[754];
} OptionWork;

typedef struct OptionStatus {
    int selection[8][8];
    unsigned char rest[0x1fa0 - 0x100];
} OptionStatus;

extern OptionMenu ost[8];
extern OptionStatus gstatus;
extern OptionWork *ocp;
extern void OCommandMsgSetAnime(int frame, int id, int type, int x0, int y0, int x1, int y1);
extern void KPutsFade(unsigned int id, int on, int time);

static __inline__ int Selected(int menu, unsigned int row, OptionCommand *command)
{
    int eligible;
    unsigned int type;

    if (menu >= 8 || row >= 8)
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
    OptionMessage *message = &ocp->pool[96];
    OptionMessageList *list = &ocp->list[96];
    int i;

    list->flags = 0;
    list->head = 0;
    for (i = 17; i >= 0; i--, message++) {
        message->active = 0;
        message->style = 0;
        message->next = 0;
    }
}

void OptionSetAnimeCommandFade(int frame, int type, int menu, int selected)
{
    OptionMenu *data;
    OptionCommand *command;
    OptionCommand *rowdata;
    unsigned int row, item;
    int selection;

    if (menu >= 8)
        return;
    data = &ost[menu];
    OCommandMsgSetAnime(frame, data->title.id + 97, type, selected, 0, 0, 0);
    for (row = 0; row < 8 && (command = &data->rows[row][0])->id != 76; row++) {
        OCommandMsgSetAnime(frame, command->id + 97, type, selected, 0, 0, 0);
        selection = Selected(menu, row, command);
        rowdata = data->rows[row];
        for (item = 0; item < 7; item++) {
            command = &rowdata[item + 1];
            switch ((unsigned int)command->type) {
            case 1:
                if (selection == item)
                    OCommandMsgSetAnime(frame, command->id + 97, type, selected, 0, 0, 0);
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                OCommandMsgSetAnime(frame, command->type + 4, type, 0, 0, 0, 0);
                break;
            case 10:
                if (ocp->bgm_text < 256)
                    KPutsFade(ocp->bgm_text, type == 1, 16);
                OCommandMsgSetAnime(frame, command->type + 4, type, 0, 0, 0, 0);
                break;
            }
        }
    }
    ClearMessages();
}
