#include "044_kanji.h"

enum {
    GLYPH_LEAVE_LEFT = 2,
    STRING_CLEAR_ON_END = 3,
    STRING_TRANSITION_FRAMES = 12,
    SEAT_FADE_FRAMES = 16,
    SEAT_VERTICAL_MARGIN = 16,
    MESSAGE_WINDOW_WIDTH = 640,
    TEXT_HANDLE_BITS = 16,
    TEXT_HANDLE_MASK = 0xffff,
    TEXT_ENTRY_COUNT = KC_ENTRIES,
    NEW_TEXT_ENTRY = TEXT_ENTRY_COUNT
};

#if DW2_REGION >= DW2_REGION_US
/* US: the pen position is absolute; the window position stays. */
static __inline__ void SetWindowPosition(void)
{
    int x = kc.x;

    kc.cursor_x = 0;
    kc.cursor_y = 0;
    kc.offset_x = x;
    kc.offset_y = kc.y;
    /* FAKEMATCH: zero-byte late use of x lengthens its life so y takes v0 as in the original. */
    __asm__("" : : "r"(x));
}

static __inline__ int SetSeat(int seat, int y, int height)
{
    return KPutsSeatSub(seat, 0, (y - SEAT_VERTICAL_MARGIN) / gResV_div + kc.cursor_y,
                       MESSAGE_WINDOW_WIDTH, (height + 2 * SEAT_VERTICAL_MARGIN) / gResV_div,
                       SEAT_FADE_FRAMES);
}
#else
static __inline__ void SetWindowPosition(int x, int y)
{
    kc.x = x;
    kc.y = y / gResV_div;
    kc.cursor_x = 0;
    kc.cursor_y = 0;
    kc.offset_x = 0;
    kc.offset_y = 0;
}

static __inline__ int SetSeat(int seat, int y, int height)
{
    return KPutsSeatSub(seat, 0, (y * gResV_div - SEAT_VERTICAL_MARGIN) / gResV_div,
                       MESSAGE_WINDOW_WIDTH, (height + 2 * SEAT_VERTICAL_MARGIN) / gResV_div,
                       SEAT_FADE_FRAMES);
}
#endif

static __inline__ void StringAnimeSet(unsigned int id, int active, int mode, int time)
{
    if (kc.entry[id].active) {
        SpAnim *p = &kc.str_anim[id];
        /* FAKEMATCH: the original has a scheduling barrier (loop notes) between the
           record address and the first store, so li 1 issues after the addu instead
           of filling the mult stall; an empty loop (e.g. a no-op debug macro) gives it. */
        do {
        } while (0);
        p->active = active;
        p->mode = mode;
        p->time = time;
        p->counter = 0;
    }
}

int KPutsR2L(char *str, unsigned int previous_handle)
{
    unsigned int previous_string = previous_handle, seat;
    int new_string;
    int retire_previous = 0;
    unsigned int sprite;

    seat = previous_string >> TEXT_HANDLE_BITS;
    previous_string &= TEXT_HANDLE_MASK;
#if DW2_REGION >= DW2_REGION_US
    SetWindowPosition();
    KWindowCentering(str);
    new_string = KPutsMain(str, STRING_TRANSITION_FRAMES, NEW_TEXT_ENTRY, 1);
    seat = SetSeat(seat, kc.y, kc.offset_y - kc.y + (int)kc.moji_h);
#else
    SetWindowPosition(kc.x, kc.y * gResV_div);
    KWindowCentering(str);
    new_string = KPutsMain(str, STRING_TRANSITION_FRAMES, NEW_TEXT_ENTRY);
    seat = SetSeat(seat, kc.y, (kc.offset_y + 1) * (int)kc.moji_h);
#endif
    if (previous_string < TEXT_ENTRY_COUNT && kc.entry[previous_string].active) {
        retire_previous = 1;
        for (sprite = kc.entry[previous_string].start;
             sprite <= kc.entry[previous_string].end; sprite++)
            KPutsSpAnimeSet(sprite, GLYPH_LEAVE_LEFT, STRING_TRANSITION_FRAMES, 0, 0, 0, 0, 0, 0);
        if (retire_previous)
            StringAnimeSet(previous_string, 1, STRING_CLEAR_ON_END, STRING_TRANSITION_FRAMES);
    }
    return (seat << TEXT_HANDLE_BITS) | new_string;
}
