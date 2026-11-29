/* port/host_windows/input.c: the pad (dw2host.dll).

   dw2_host->pad reports a DualShock 2 to the port's scePadRead (port/src/services.c): button bits (bit set =
   pressed; select l3 r3 start up right down left l2 r2 l1 r1 triangle circle cross square from bit 0) and the
   two sticks (right x, right y, left x, left y; 0x80 is the centre, 0 is left or up).

   Port 1 is the first XInput controller and the keyboard together; port 2 is the second controller.
   Keyboard (while the window has the focus), as it is until the user changes it:
     arrows        directional buttons      W A S D       left stick (fixed)
     J  square     K  cross     L  circle    I  triangle
     Q  L1         E  R1        1  L2        3  R2
     Enter  start  Backspace  select         Z  L3         C  R3
   F12 or both sticks clicked: a screenshot (screenshots beside the program).

   Bindings: each of the pad's 16 buttons has one key and one controller button (key_bind, pad_bind; the keys= and
   buttons= lines of dw2.ini). The game's option screen changes them (Options > CONTROLLER > BUTTON REMAP,
   port/include/pc_option_rows.h) through input_bind: it names a button's bindings, and it captures the next key
   or controller button pressed as a button's new binding (the button that had it gets the old one, so no two
   share). While a capture waits the pad reports nothing. */
#include "host.h"
#include <stdio.h>
#include <stdlib.h>

enum { B_SELECT = 1 << 0, B_L3 = 1 << 1, B_R3 = 1 << 2, B_START = 1 << 3, B_UP = 1 << 4, B_RIGHT = 1 << 5,
       B_DOWN = 1 << 6, B_LEFT = 1 << 7, B_L2 = 1 << 8, B_R2 = 1 << 9, B_L1 = 1 << 10, B_R1 = 1 << 11,
       B_TRIANGLE = 1 << 12, B_CIRCLE = 1 << 13, B_CROSS = 1 << 14, B_SQUARE = 1 << 15 };

/* by the pad's bit (select l3 r3 start up right down left l2 r2 l1 r1 triangle circle cross square): the key, and
   the controller's button (the bit of XInput's button word, 16 the left trigger, 17 the right) */
static const unsigned char key_default[16] = { VK_BACK, 'Z', 'C', VK_RETURN, VK_UP, VK_RIGHT, VK_DOWN, VK_LEFT,
                                               '1', '3', 'Q', 'E', 'I', 'L', 'K', 'J' };
static const unsigned char pad_default[16] = { 5, 6, 7, 4, 0, 3, 1, 2, 16, 17, 8, 9, 15, 13, 12, 14 };
static unsigned char key_bind[16], pad_bind[16];
static int bind_ready;
static volatile int capture = -1;        /* the button a capture waits for, or -1 */
static int capture_armed;                /* everything was let go since the capture began */

static void bind_init(void)
{
    if (!bind_ready) {
        memcpy(key_bind, key_default, 16);
        memcpy(pad_bind, pad_default, 16);
        bind_ready = 1;
    }
}

typedef struct { WORD buttons; BYTE lt, rt; SHORT lx, ly, rx, ry; } xi_gamepad;
typedef struct { DWORD packet; xi_gamepad pad; } xi_state;
typedef DWORD (WINAPI *xi_get_state_t)(DWORD, xi_state *);
static xi_get_state_t xi_get_state;

void input_init(void)
{
    static const char *dlls[3] = { "xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll" };
    int i;
    for (i = 0; i < 3 && !xi_get_state; i++) {
        HMODULE m = LoadLibraryA(dlls[i]);
        if (m)
            xi_get_state = (xi_get_state_t)GetProcAddress(m, "XInputGetState");
    }
    host_log(xi_get_state ? "controllers: XInput" : "controllers: XInput not available, keyboard only");
}

static unsigned char axis(int v, int invert)
{
    int a = invert ? -v - 1 : v;          /* -32768..32767 */
    a = (a + 32768) >> 8;
    return (unsigned char)(a < 0 ? 0 : a > 255 ? 255 : a);
}

static int down(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

/* the controller's buttons as one word: XInput's, with the triggers as bits 16 and 17 */
static unsigned int pad_word(const xi_state *s)
{
    return s->pad.buttons | (s->pad.lt > 30 ? 0x10000u : 0) | (s->pad.rt > 30 ? 0x20000u : 0);
}

int input_pad(int port, unsigned int *buttons, unsigned char sticks[4])
{
    unsigned int b = 0;
    int present = 0, i;
    xi_state s;
    bind_init();
    sticks[0] = sticks[1] = sticks[2] = sticks[3] = 0x80;
    if (capture >= 0)
        return port == 0;                 /* a new binding is being pressed: not the game's business */
    if (xi_get_state && port >= 0 && port < 2 && xi_get_state((DWORD)port, &s) == 0) {
        unsigned int w = pad_word(&s);
        present = 1;
        for (i = 0; i < 16; i++)
            if (w & (1u << pad_bind[i])) b |= 1u << i;
        sticks[0] = axis(s.pad.rx, 0);
        sticks[1] = axis(s.pad.ry, 1);
        sticks[2] = axis(s.pad.lx, 0);
        sticks[3] = axis(s.pad.ly, 1);
        {   /* both sticks clicked: a screenshot (video.c) */
            static int both_was[2];
            int both = (s.pad.buttons & 0x00c0) == 0x00c0;
            if (both && !both_was[port])
                video_screenshot();
            both_was[port] = both;
        }
    }
    if (port == 0) {
        present = 1;
        if (video_focused) {
            for (i = 0; i < 16; i++)
                if (key_bind[i] && down(key_bind[i])) b |= 1u << i;
            if (down('A')) sticks[2] = 0x00;
            if (down('D')) sticks[2] = 0xff;
            if (down('W')) sticks[3] = 0x00;
            if (down('S')) sticks[3] = 0xff;
        }
    }
    *buttons |= b;
    return present;
}

/* ---------------------------------------------------------------- bindings (dw2_host_api.bind) */

static int key_free(int vk)
{
    /* not the mouse, the left stick's keys, the host's own function keys, or the left/right twins of a modifier */
    if (vk < 8 || vk == 'W' || vk == 'A' || vk == 'S' || vk == 'D' || (vk >= VK_F5 && vk <= VK_F12) ||
        (vk >= 0xa0 && vk <= 0xa5) || vk == VK_ESCAPE || vk == VK_LWIN || vk == VK_RWIN)
        return 0;
    return 1;
}

static void key_name(int vk, char *out, int size)
{
    static const struct { int vk; const char *name; } named[] = {
        { VK_BACK, "BACKSPACE" }, { VK_TAB, "TAB" }, { VK_RETURN, "ENTER" }, { VK_SHIFT, "SHIFT" }, { VK_CONTROL, "CTRL" },
        { VK_MENU, "ALT" }, { VK_SPACE, "SPACE" }, { VK_PRIOR, "PAGE UP" }, { VK_NEXT, "PAGE DOWN" }, { VK_END, "END" },
        { VK_HOME, "HOME" }, { VK_LEFT, "LEFT" }, { VK_UP, "UP" }, { VK_RIGHT, "RIGHT" }, { VK_DOWN, "DOWN" },
        { VK_INSERT, "INSERT" }, { VK_DELETE, "DELETE" }, { VK_CAPITAL, "CAPS LOCK" }, { VK_OEM_COMMA, "COMMA" },
        { VK_OEM_PERIOD, "PERIOD" }, { VK_OEM_MINUS, "MINUS" }, { VK_OEM_PLUS, "PLUS" }, { VK_OEM_1, "SEMICOLON" },
        { VK_OEM_2, "SLASH" }, { VK_OEM_3, "GRAVE" }, { VK_OEM_4, "LEFT BRACKET" }, { VK_OEM_5, "BACKSLASH" },
        { VK_OEM_6, "RIGHT BRACKET" }, { VK_OEM_7, "QUOTE" },
    };
    unsigned int i;
    if ((vk >= '0' && vk <= '9') || (vk >= 'A' && vk <= 'Z')) { snprintf(out, (size_t)size, "%c", vk); return; }
    if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) { snprintf(out, (size_t)size, "NUM %d", vk - VK_NUMPAD0); return; }
    if (vk >= VK_F1 && vk <= VK_F24) { snprintf(out, (size_t)size, "F%d", vk - VK_F1 + 1); return; }
    for (i = 0; i < sizeof named / sizeof named[0]; i++)
        if (named[i].vk == vk) { snprintf(out, (size_t)size, "%s", named[i].name); return; }
    if (!vk) snprintf(out, (size_t)size, "NONE");
    else snprintf(out, (size_t)size, "KEY %d", vk);
}

static const char *pad_name(int code)
{
    static const char *const names[18] = { "UP", "DOWN", "LEFT", "RIGHT", "START", "BACK", "LS", "RS", "LB", "RB", "10", "11",
                                           "A", "B", "X", "Y", "LT", "RT" };
    return code >= 0 && code < 18 ? names[code] : "NONE";
}

void settings_changed(void);             /* video.c: write dw2.ini */

/* dw2_host_api.bind. op 0: the names of `button`'s key and controller button into text ("J / X"). 1: wait for
   the next key or controller button as its new binding. 2: how that goes (0 waiting, 1 bound, -1 given up with
   Escape). 3: every binding as it was at first. */
int input_bind(int op, int button, char *text, int size)
{
    bind_init();
    if (op == 3) {
        memcpy(key_bind, key_default, 16);
        memcpy(pad_bind, pad_default, 16);
        capture = -1;
        settings_changed();
        return 1;
    }
    if (button < 0 || button > 15)
        return -1;
    if (op == 0) {
        char k[24];
        key_name(key_bind[button], k, sizeof k);
        if (text && size > 0)
            snprintf(text, (size_t)size, "%s / %s", k, pad_name(pad_bind[button]));
        return 1;
    }
    if (op == 1) {
        capture_armed = 0;
        capture = button;
        return 1;
    }
    if (op == 2) {
        xi_state s;
        unsigned int w = 0;
        int vk, any = 0, i;
        if (capture < 0)
            return 1;
        if (xi_get_state && xi_get_state(0, &s) == 0)
            w = pad_word(&s);
        if (video_focused && down(VK_ESCAPE)) {
            capture = -1;
            return -1;
        }
        if (!capture_armed) {                /* the press that chose the row must end first */
            for (vk = 8; vk < 255 && !any; vk++)
                if (video_focused && key_free(vk) && down(vk)) any = 1;
            if (!any && !w)
                capture_armed = 1;
            return 0;
        }
        for (i = 0; i < 18; i++)
            if (w & (1u << i)) {
                int k;
                for (k = 0; k < 16; k++)
                    if (pad_bind[k] == i) pad_bind[k] = pad_bind[capture];
                pad_bind[capture] = (unsigned char)i;
                capture = -1;
                settings_changed();
                return 1;
            }
        {   /* tests: DW2_BINDTEST=VK is that key pressed, half a second into every capture */
            static int test = -1, count;
            char v[16];
            if (test < 0) test = GetEnvironmentVariableA("DW2_BINDTEST", v, sizeof v) ? atoi(v) : 0;
            if (test && ++count >= 30) {
                int k;
                count = 0;
                for (k = 0; k < 16; k++)
                    if (key_bind[k] == test) key_bind[k] = key_bind[capture];
                key_bind[capture] = (unsigned char)test;
                capture = -1;
                settings_changed();
                return 1;
            }
        }
        if (video_focused)
            for (vk = 8; vk < 255; vk++)
                if (key_free(vk) && down(vk)) {
                    int k;
                    for (k = 0; k < 16; k++)
                        if (key_bind[k] == vk) key_bind[k] = key_bind[capture];
                    key_bind[capture] = (unsigned char)vk;
                    capture = -1;
                    settings_changed();
                    return 1;
                }
        return 0;
    }
    return -1;
}

/* dw2.ini: the two lines, and reading them back */
int input_settings_text(char *out, int size)
{
    int n, i;
    bind_init();
    n = snprintf(out, (size_t)size, "; keys, buttons: the key and the controller button of each pad button, in the order select l3 r3\r\n"
                                    "; start up right down left l2 r2 l1 r1 triangle circle cross square. A key is its Windows\r\n"
                                    "; virtual-key number (J is 74, Enter 13, the arrows 37 to 40); a controller button is 0 up,\r\n"
                                    "; 1 down, 2 left, 3 right, 4 start, 5 back, 6 LS, 7 RS, 8 LB, 9 RB, 12 A, 13 B, 14 X, 15 Y,\r\n"
                                    "; 16 LT, 17 RT. Delete the two lines for the defaults.\r\nkeys=");
    for (i = 0; i < 16; i++) n += snprintf(out + n, (size_t)(size - n), i ? ",%d" : "%d", key_bind[i]);
    n += snprintf(out + n, (size_t)(size - n), "\r\nbuttons=");
    for (i = 0; i < 16; i++) n += snprintf(out + n, (size_t)(size - n), i ? ",%d" : "%d", pad_bind[i]);
    n += snprintf(out + n, (size_t)(size - n), "\r\n");
    return n;
}

int input_setting(const char *key, const char *val)
{
    unsigned char *to = !strcmp(key, "keys") ? key_bind : !strcmp(key, "buttons") ? pad_bind : 0;
    int i;
    if (!to)
        return 0;
    bind_init();
    for (i = 0; i < 16 && *val; i++) {
        int v = atoi(val);
        if (to == pad_bind ? (v >= 0 && v < 18) : (v >= 0 && v < 255))
            to[i] = (unsigned char)v;
        while (*val && *val != ',') val++;
        if (*val) val++;
    }
    return 1;
}
