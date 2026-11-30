#define OC_REGION_ONLY
#include "047_option.h"
#include "003_system.h"

typedef struct Command416 {unsigned count;int id,x,y,width,height;unsigned short type,special;} Command416;
typedef struct Row416 {Command416 main,sub[7];} Row416;
typedef struct Menu416 {Command416 title;Row416 rows[8];} Menu416;
#if DW2_PLATFORM == DW2_PLATFORM_PC
typedef struct Menu416Pc {Command416 title;Row416 rows[9];} Menu416Pc;   /* (047_option.h, OC_PAGE_PTR) */
#define Menu416View Menu416Pc
#else
#define Menu416View Menu416
#endif
typedef struct Option416 {char pad[OC_OFS(0x38d70)];int ended,ticks,unused,menu,pending;unsigned selected;char gap[(0x38ed8 + OC_GROW)-0x38d88];u64 trigger,repeat;} Option416;
extern Option416 *ocp;extern Menu416 ost[];
extern struct {unsigned values[8][8];char gap[0x1e1c-256];int enabled3,enabled6;} gstatus;
enum {
    OPTION_PAD_COUNT = 14,
    OPTION_PAD_UP = 0x10,
    OPTION_PAD_RIGHT = 0x20,
    OPTION_PAD_DOWN = 0x40,
    OPTION_PAD_LEFT = 0x80,
    OPTION_PAD_L1 = 0x400,
    OPTION_PAD_CIRCLE = 0x2000,
    OPTION_PAD_CROSS = 0x4000
};

extern u64 opad[OPTION_PAD_COUNT];
extern void OptionMCardKPutsClear(void), OSeBatsu(void), OSeMaru(void), OSeMove(void);
extern void kSndWrapBGMstop(void), OBGMTestPlayingKPuts(int), kSndWrapFlush(int);
extern int OptionSpecialCommand(int, Command416 *), OptionSpecialCommand2(int, Command416 *);
#if DW2_PLATFORM == DW2_PLATFORM_PC
extern int PcOptionConfirm(int frame, int menu, int special);   /* port/include/pc_option_rows.h (OptionInit.c) */
#endif

static __inline__ void Exit416(void)
{
    kSndWrapBGMstop();
    OBGMTestPlayingKPuts(0);
    kSndWrapFlush(1);
    if (!ocp->menu)
        ocp->ended = 1;
    else
        ocp->pending = 0;
}

static __inline__ int Adjustable416(unsigned type)
{
    int result = 0;
    switch (type) {
    case 2:
    case 3:
    case 4:
        result = 1;
        break;
    }
    return result;
}

int OptionMainInput(int frame)
{
    unsigned count = OC_PAGE_PTR(Menu416View, ocp->menu)->title.count;
    Command416 *command = &OC_PAGE_PTR(Menu416View, ocp->menu)->rows[ocp->selected].main;
    unsigned pad_index;
    int result;
    u64 triggered = pad_tr;
    u64 repeated = pad_rp;

    ocp->trigger = triggered;
    ocp->repeat = repeated;
    result = 0;
    for (pad_index = 0; pad_index < OPTION_PAD_COUNT; pad_index++) {
        u64 trigger = ocp->trigger & opad[pad_index];

        /* An L1 trigger goes straight to repeat handling. */
        if (trigger == OPTION_PAD_L1)
            goto repeat_input;
        if (trigger < OPTION_PAD_L1 + 1)
            goto repeat_input;
#if DW2_REGION >= DW2_REGION_US
        /* The US release swaps the buttons: cross confirms and circle cancels. */
        if (trigger == OPTION_PAD_CIRCLE)
            goto cancel_input;
        if (trigger < OPTION_PAD_CIRCLE + 1)
            goto repeat_input;
        if (trigger == OPTION_PAD_CROSS)
            goto confirm_input;
        goto repeat_input;

cancel_input:
#else
        if (trigger == OPTION_PAD_CIRCLE)
            goto confirm_input;
        if (trigger < OPTION_PAD_CIRCLE + 1)
            goto repeat_input;
        if (trigger != OPTION_PAD_CROSS)
            goto repeat_input;
#endif

        OptionMCardKPutsClear();
        OSeBatsu();
        Exit416();
        return 0;

confirm_input:
        OptionMCardKPutsClear();
        OSeMaru();
        if (ocp->selected == count - 1) {
            Exit416();
        } else {
            if (!ocp->menu)
                ocp->pending = ocp->selected + 1;
#if DW2_PLATFORM == DW2_PLATFORM_PC
            if (PcOptionConfirm(frame, ocp->menu, command->special)) {   /* a PC row with a screen of its own */
                result = 1;
                break;
            }
#endif
            if (OptionSpecialCommand(frame, command)) {
                result = 1;
                break;
            }
        }
        /* FAKEMATCH: the empty nested do-while(0) loops raise flow's loop depth for this set,
           so result gets 8 weighted refs and outranks pad_index for a3 in global alloc. */
        do do result = 0; while (0); while (0);
        break;

repeat_input:
        switch (ocp->repeat & opad[pad_index]) {
        case OPTION_PAD_UP:
            OptionMCardKPutsClear();
            OSeMove();
            ocp->selected = ocp->selected ? ocp->selected - 1 : count - 1;
            if (!gstatus.enabled6 && !ocp->menu && ocp->selected == 6)
                ocp->selected = 5;
            if (!gstatus.enabled3 && ocp->menu == 3 && ocp->selected == 3)
                ocp->selected = 2;
            return 0;
        case OPTION_PAD_DOWN:
            OptionMCardKPutsClear();
            OSeMove();
            ocp->selected = (ocp->selected + 1) % count;
            if (!gstatus.enabled6 && !ocp->menu && ocp->selected == 6)
                ocp->selected = 7;
            if (!gstatus.enabled3 && ocp->menu == 3 && ocp->selected == 3)
                ocp->selected = 4;
            return 0;
        case OPTION_PAD_LEFT:
            if (Adjustable416(command->type)) {
                unsigned value;
                OSeMove();
                value = gstatus.values[ocp->menu][ocp->selected];
                switch ((unsigned)command->type) {
                case 2:
                case 4:
                    value = value ? value - 1 : command->count - 1;
                    break;
                case 3:
                    value = value ? value - 1 : 0;
                    break;
                }
                gstatus.values[ocp->menu][ocp->selected] = value;
                OptionSpecialCommand2(frame, command);
            }
            return 0;
        case OPTION_PAD_RIGHT:
            if (Adjustable416(command->type)) {
                unsigned value;
                OSeMove();
                value = gstatus.values[ocp->menu][ocp->selected];
                switch ((unsigned)command->type) {
                case 2:
                case 4:
                    value = (value + 1) % command->count;
                    break;
                case 3:
                    value++;
                    if (value > command->count - 1)
                        value = command->count - 1;
                    break;
                }
                gstatus.values[ocp->menu][ocp->selected] = value;
                OptionSpecialCommand2(frame, command);
            }
            return 0;
        }
    }

    return result;
}
