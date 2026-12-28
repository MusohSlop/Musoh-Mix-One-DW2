/* dw2_prompts.h: whose buttons the game's button prompts show (dw2_host_api.prompt; port/src/prompts.c draws them), and
   what each maker calls them. Shared by the hosts and the port.

   A control's code is the one of the bindings (port/host_windows/input.c): 0 up, 1 down, 2 left, 3 right, 4 start, 5
   back, 6 and 7 the sticks' clicks, 8 and 9 the shoulders, 12 to 15 the bottom, right, left and top face button, 16 and
   17 the triggers, 18 to 21 the back buttons, 22 and 23 the trackpads' clicks. */
#ifndef DW2_PROMPTS_H
#define DW2_PROMPTS_H

/* the kinds of device, also the values of DW2_OPT_PROMPTS (there 0 is: the one used last) */
enum { DW2_PROMPT_GAME = 0 /* the game's own signs and texts, as on the PS2 */, DW2_PROMPT_PS = 1, DW2_PROMPT_XBOX = 2,
       DW2_PROMPT_SWITCH = 3, DW2_PROMPT_STEAM = 4, DW2_PROMPT_KEYS = 5, DW2_PROMPT_KINDS = 6 };
#define DW2_PROMPTS_ORIGINAL 6              /* DW2_OPT_PROMPTS: always the game's own (DW2_PROMPT_GAME) */
#define DW2_PROMPTS_MAX 6

/* what the front of the control says. `form`: of a Switch pad 1 a left Joy-Con held sideways, 2 a right one (0 a whole
   pad); of a PlayStation one 1 a DualSense. "^", "v", "<" and ">" are arrows. */
static __inline__ const char *dw2_pad_label(int kind, int form, int code)
{
    static const char *const xbox[24] = { "^", "v", "<", ">", "MENU", "VIEW", "LS", "RS", "LB", "RB", "", "", "A", "B", "X", "Y",
                                          "LT", "RT", "P1", "P2", "P3", "P4", "L PAD", "R PAD" };
    static const char *const ps[24] = { "^", "v", "<", ">", "OPTIONS", "SHARE", "L3", "R3", "L1", "R1", "", "", "X", "O", "[]",
                                        "/\\", "L2", "R2", "L4", "R4", "L5", "R5", "L PAD", "R PAD" };
    static const char *const sw[3][24] = {
        { "^", "v", "<", ">", "+", "-", "LS", "RS", "L", "R", "", "", "B", "A", "Y", "X", "ZL", "ZR", "GL", "GR", "", "", "", "" },
        { "", "", "", "", "-", "CAPTURE", "LS", "", "SL", "SR", "", "", "<", "v", "^", ">", "L", "ZL", "", "", "", "", "", "" },
        { "", "", "", "", "+", "HOME", "RS", "", "SL", "SR", "", "", "A", "X", "B", "Y", "R", "ZR", "", "", "", "", "", "" } };
    static const char *const steam[24] = { "^", "v", "<", ">", "MENU", "VIEW", "L3", "R3", "L1", "R1", "", "", "A", "B", "X", "Y",
                                           "L2", "R2", "L4", "R4", "L5", "R5", "L PAD", "R PAD" };
    if (code < 0 || code > 23) return "";
    if (kind == DW2_PROMPT_PS) return code == 5 && form == 1 ? "CREATE" : ps[code];
    if (kind == DW2_PROMPT_SWITCH) return sw[form == 1 || form == 2 ? form : 0][code];
    return kind == DW2_PROMPT_STEAM ? steam[code] : xbox[code];
}

/* the kind a USB vendor's pads are of */
static __inline__ int dw2_vendor_kind(unsigned int vendor)
{
    return vendor == 0x054c ? DW2_PROMPT_PS : vendor == 0x057e ? DW2_PROMPT_SWITCH : vendor == 0x28de ? DW2_PROMPT_STEAM :
           DW2_PROMPT_XBOX;
}

/* A mapper may know the original USB IDs even without a controller
   type. These select the legends for a single device. A paired set
   of Joy-Cons uses the whole controller's labels (form 0). */
static __inline__ int dw2_vendor_form(unsigned int vendor, unsigned int product)
{
    if (vendor == 0x054c) return product == 0x0ce6 || product == 0x0df2;
    if (vendor == 0x057e) return product == 0x2006 ? 1 : product == 0x2007 ? 2 : 0;
    return 0;
}

/* DW2_OPT_PROMPTS by name: the `prompts` line of dw2.ini and DW2_PROMPTS; -1 for no such name */
static __inline__ const char *dw2_prompts_name(int style)
{
    static const char *const names[DW2_PROMPTS_MAX + 1] = { "auto", "playstation", "xbox", "switch", "steam", "keyboard",
                                                            "original" };
    return names[style > 0 && style <= DW2_PROMPTS_MAX ? style : 0];
}
static __inline__ int dw2_prompts_parse(const char *v)
{
    int i, k;
    for (i = 0; i <= DW2_PROMPTS_MAX; i++) {
        const char *n = dw2_prompts_name(i);
        for (k = 0; n[k] && (v[k] | 32) == n[k]; k++) {}
        if (!n[k] && !((v[k] | 32) >= 'a' && (v[k] | 32) <= 'z')) return i;
    }
    return -1;
}

/* Which device player one used last. Only something new counts: a button that was not down, a stick that leaves its
   middle by half its way, a bound key. So a pad that lies on the table, one that drifts, and one with a stuck button
   change nothing. */
typedef struct { int last /* 0 nothing yet, 1 a controller, 2 the keyboard */, pad, away; unsigned int word, keys; } dw2_last_used;

static __inline__ void dw2_prompt_watch(dw2_last_used *u, int pad /* its number from 1, 0 none */, unsigned int word,
                                        int lx, int ly, int rx, int ry, unsigned int keys)
{
    int v[4], i, most = 0, away;
    v[0] = lx; v[1] = ly; v[2] = rx; v[3] = ry;
    for (i = 0; i < 4; i++) {
        int d = v[i] < 0 ? -v[i] : v[i];
        if (d > most) most = d;
    }
    if (pad != u->pad) { u->pad = pad; u->word = 0; u->away = 0; }
    away = most > 16000 ? 1 : most < 8000 ? 0 : u->away;
    if (pad && ((word & ~u->word) || (away && !u->away))) u->last = 1;
    if (keys & ~u->keys) u->last = 2;
    u->word = pad ? word : 0;
    u->away = pad ? away : 0;
    u->keys = keys;
}

/* the kind to show: the chosen one, or the one used last (`pad_kind` 0: no controller is there) */
static __inline__ int dw2_prompt_kind(const dw2_last_used *u, int style, int pad_kind)
{
    if (style > 0) return style < DW2_PROMPT_KINDS ? style : DW2_PROMPT_GAME;
    return u->last != 2 && pad_kind ? pad_kind : DW2_PROMPT_KEYS;
}
#endif
