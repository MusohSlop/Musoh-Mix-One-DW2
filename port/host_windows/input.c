/* port/host_windows/input.c: the pad (dw2host.dll).

   dw2_host->pad reports a DualShock 2 to the port's scePadRead (port/src/services.c): button bits (bit set =
   pressed; select l3 r3 start up right down left l2 r2 l1 r1 triangle circle cross square from bit 0) and the
   two sticks (right x, right y, left x, left y; 0x80 is the centre, 0 is left or up).

   Port 1 is the first controller and the keyboard together; port 2 is the second controller. A controller is an
   XInput one (Xbox and the like, a Steam Deck's own through Steam) or a PlayStation one read as a HID device
   (DUALSHOCK 4, DualSense: below).
   Keyboard (while the window has the focus), as it is until the user changes it:
     arrows        directional buttons      W A S D       left stick (fixed)
     J  square     K  cross     L  circle    I  triangle
     Q  L1         E  R1        1  L2        3  R2
     Enter  start  Backspace  select         Z  L3         C  R3
   F12 or both sticks clicked: a screenshot (screenshots beside the program).

   Bindings: each of the pad's 16 buttons has one key and one controller button (key_bind, pad_bind; the keys= and
   buttons= lines of dw2.ini). input_bind (the host interface's `bind`; no screen of the game uses it now) names a
   button's bindings, and it captures the next key or controller button pressed as a button's new binding (the
   button that had it gets the old one, so no two share). While a capture waits the pad reports nothing. */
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
typedef struct { WORD left, right; } xi_vibration;          /* the heavy motor, the light one: 0 to 65535 */
typedef DWORD (WINAPI *xi_set_state_t)(DWORD, xi_vibration *);
static xi_set_state_t xi_set_state;

/* ---------------------------------------------------------------- PlayStation controllers

   A DUALSHOCK 4 or a DualSense is not an XInput controller: Windows shows it as a plain HID device. It is read
   here directly, by USB or Bluetooth, and handed on in XInput's form, so the bindings, the sticks and everything
   after are the same for it: cross is A, circle B, square X, triangle Y, L1 and R1 the shoulders, L2 and R2 the
   triggers, OPTIONS is START and SHARE or CREATE is BACK. (No vibration: that is an output report of its own.)

   The reports (their first byte is the report's number):
     DUALSHOCK 4      01 (USB, and Bluetooth until asked for more), 11 (Bluetooth, two bytes further on):
                      left x, left y, right x, right y, the hat and the four signs, the shoulders and the rest,
                      PS and the touch pad, L2, R2
     DualSense, USB   01: left x, left y, right x, right y, L2, R2, a counter, the hat and the signs, the rest
     DualSense, BT    31: the same one byte further on; or 01 in the DUALSHOCK 4's short form
   A controller that another program also offers as an XInput one (Steam, DS4Windows) is then there twice: as the
   first controller through XInput, and once more after it. */
#include <setupapi.h>
#define PS_MAX 4
typedef struct {
    HANDLE h;
    OVERLAPPED ov;
    unsigned char buf[600];
    DWORD len;
    int kind, bt, pending;                /* kind: 1 DUALSHOCK 4, 2 DualSense */
    char path[300];
    volatile LONG live;
    xi_state st;
} ps_pad;
static ps_pad ps[PS_MAX];

static SHORT ps_axis(int v, int invert)
{
    int a = invert ? (127 - v) * 257 : (v - 128) * 257;
    return (SHORT)(a < -32768 ? -32768 : a > 32767 ? 32767 : a);
}

/* one input report into XInput's form; 0 when it is not one that says where the buttons are */
static int ps_parse(int kind, int bt, const unsigned char *r, int n, xi_state *out)
{
    static const WORD hat[9] = { 0x1, 0x1 | 0x8, 0x8, 0x2 | 0x8, 0x2, 0x2 | 0x4, 0x4, 0x1 | 0x4, 0 };   /* up, up right, ... */
    int sticks, face, l2, r2;
    WORD b = 0;
    if (kind == 2 && !bt && r[0] == 0x01 && n >= 11) {        /* DualSense by USB */
        sticks = 1; l2 = 5; r2 = 6; face = 8;
    } else if (kind == 2 && r[0] == 0x31 && n >= 12) {        /* DualSense by Bluetooth, the full report */
        sticks = 2; l2 = 6; r2 = 7; face = 9;
    } else if (r[0] == 0x01 && n >= 10) {                     /* the DUALSHOCK 4's form */
        sticks = 1; face = 5; l2 = 8; r2 = 9;
    } else if (kind == 1 && r[0] == 0x11 && n >= 12) {        /* DUALSHOCK 4 by Bluetooth, the full report */
        sticks = 3; face = 7; l2 = 10; r2 = 11;
    } else {
        return 0;
    }
    b |= hat[(r[face] & 15) > 8 ? 8 : (r[face] & 15)];
    if (r[face] & 0x10) b |= 0x4000;       /* square: X */
    if (r[face] & 0x20) b |= 0x1000;       /* cross: A */
    if (r[face] & 0x40) b |= 0x2000;       /* circle: B */
    if (r[face] & 0x80) b |= 0x8000;       /* triangle: Y */
    if (r[face + 1] & 0x01) b |= 0x0100;   /* L1 */
    if (r[face + 1] & 0x02) b |= 0x0200;   /* R1 */
    if (r[face + 1] & 0x10) b |= 0x0020;   /* SHARE, CREATE: BACK */
    if (r[face + 1] & 0x20) b |= 0x0010;   /* OPTIONS: START */
    if (r[face + 1] & 0x40) b |= 0x0040;   /* L3 */
    if (r[face + 1] & 0x80) b |= 0x0080;   /* R3 */
    out->pad.buttons = b;
    out->pad.lt = r[l2];
    out->pad.rt = r[r2];
    if (out->pad.lt < 31 && (r[face + 1] & 0x04)) out->pad.lt = 255;     /* (the button bit, should the travel say less) */
    if (out->pad.rt < 31 && (r[face + 1] & 0x08)) out->pad.rt = 255;
    out->pad.lx = ps_axis(r[sticks], 0);
    out->pad.ly = ps_axis(r[sticks + 1], 1);
    out->pad.rx = ps_axis(r[sticks + 2], 0);
    out->pad.ry = ps_axis(r[sticks + 3], 1);
    out->packet++;
    return 1;
}

typedef struct { ULONG size; USHORT vendor, product, version; } hid_attr;
static BOOLEAN (__stdcall *hid_attributes)(HANDLE, hid_attr *);
static void (__stdcall *hid_guid)(GUID *);
static BOOLEAN (__stdcall *hid_preparsed)(HANDLE, void **);
static BOOLEAN (__stdcall *hid_free)(void *);
static LONG (__stdcall *hid_caps)(void *, USHORT *);

static void ps_close(ps_pad *p)
{
    InterlockedExchange(&p->live, 0);
    CancelIo(p->h);
    CloseHandle(p->h);
    CloseHandle(p->ov.hEvent);
    p->h = 0;
    p->pending = 0;
    host_log("controllers: a PlayStation controller is gone");
}

/* the HID devices there are: a Sony controller not yet open is opened */
static void ps_scan(void)
{
    GUID guid;
    HDEVINFO set;
    SP_DEVICE_INTERFACE_DATA item;
    DWORD i;
    hid_guid(&guid);
    set = SetupDiGetClassDevsA(&guid, 0, 0, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE)
        return;
    item.cbSize = sizeof item;
    for (i = 0; SetupDiEnumDeviceInterfaces(set, 0, &guid, i, &item); i++) {
        static union { SP_DEVICE_INTERFACE_DETAIL_DATA_A d; char room[600]; } detail;
        hid_attr attr;
        USHORT caps[32];
        void *pp = 0;
        HANDLE h;
        int k, slot = -1, kind;
        detail.d.cbSize = sizeof detail.d;
        if (!SetupDiGetDeviceInterfaceDetailA(set, &item, &detail.d, sizeof detail, 0, 0))
            continue;
        for (k = 0; k < PS_MAX; k++) {
            if (ps[k].h && !lstrcmpiA(ps[k].path, detail.d.DevicePath))
                break;
            if (!ps[k].h && slot < 0)
                slot = k;
        }
        if (k < PS_MAX || slot < 0)
            continue;                      /* open already, or no room */
        h = CreateFileA(detail.d.DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING,
                        FILE_FLAG_OVERLAPPED, 0);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        attr.size = sizeof attr;
        kind = 0;
        if (hid_attributes(h, &attr) && attr.vendor == 0x054c)
            kind = attr.product == 0x05c4 || attr.product == 0x09cc || attr.product == 0x0ba0 ? 1 :
                   attr.product == 0x0ce6 || attr.product == 0x0df2 ? 2 : 0;
        memset(caps, 0, sizeof caps);
        if (!kind || !hid_preparsed(h, &pp) || hid_caps(pp, caps) < 0 || caps[2] < 10 || caps[2] > sizeof ps[0].buf) {
            if (pp) hid_free(pp);
            CloseHandle(h);
            continue;
        }
        hid_free(pp);
        memset(&ps[slot], 0, sizeof ps[slot]);
        ps[slot].len = caps[2];                             /* the input report's length */
        ps[slot].kind = kind;
        ps[slot].bt = kind == 1 ? caps[2] > 64 : caps[2] > 64;      /* (USB reports are 64 bytes) */
        ps[slot].ov.hEvent = CreateEventA(0, TRUE, FALSE, 0);
        lstrcpynA(ps[slot].path, detail.d.DevicePath, sizeof ps[slot].path);
        ps[slot].h = h;
        host_log("controllers: %s by %s", kind == 1 ? "DUALSHOCK 4" : "DualSense", ps[slot].bt ? "Bluetooth" : "USB");
    }
    SetupDiDestroyDeviceInfoList(set);
}

static DWORD WINAPI ps_thread(void *arg)
{
    DWORD scanned = 0;
    (void)arg;
    for (;;) {
        HANDLE ev[PS_MAX];
        int who[PS_MAX], n = 0, k;
        DWORD got, now = GetTickCount();
        if (!scanned || now - scanned > 2000) {
            scanned = now ? now : 1;
            ps_scan();
        }
        for (k = 0; k < PS_MAX; k++) {
            ps_pad *p = &ps[k];
            if (!p->h)
                continue;
            if (!p->pending) {
                ResetEvent(p->ov.hEvent);
                if (ReadFile(p->h, p->buf, p->len, &got, &p->ov)) {
                    if (ps_parse(p->kind, p->bt, p->buf, (int)got, &p->st))
                        InterlockedExchange(&p->live, 1);
                    k--;                    /* (and the next report of the same one) */
                    continue;
                }
                if (GetLastError() != ERROR_IO_PENDING) {
                    ps_close(p);
                    continue;
                }
                p->pending = 1;
            }
            who[n] = k;
            ev[n++] = p->ov.hEvent;
        }
        if (!n) {
            Sleep(250);
            continue;
        }
        got = WaitForMultipleObjects((DWORD)n, ev, FALSE, 250);
        if (got < WAIT_OBJECT_0 + (DWORD)n) {
            ps_pad *p = &ps[who[got - WAIT_OBJECT_0]];
            DWORD len = 0;
            p->pending = 0;
            if (!GetOverlappedResult(p->h, &p->ov, &len, FALSE))
                ps_close(p);
            else if (ps_parse(p->kind, p->bt, p->buf, (int)len, &p->st))
                InterlockedExchange(&p->live, 1);
        }
    }
    return 0;
}

static void ps_init(void)
{
    HMODULE m = LoadLibraryA("hid.dll");
    if (m) {
        hid_attributes = (void *)GetProcAddress(m, "HidD_GetAttributes");
        hid_guid = (void *)GetProcAddress(m, "HidD_GetHidGuid");
        hid_preparsed = (void *)GetProcAddress(m, "HidD_GetPreparsedData");
        hid_free = (void *)GetProcAddress(m, "HidD_FreePreparsedData");
        hid_caps = (void *)GetProcAddress(m, "HidP_GetCaps");
    }
    if (hid_attributes && hid_guid && hid_preparsed && hid_free && hid_caps)
        CreateThread(0, 64 << 10, ps_thread, 0, 0, 0);       /* (here: every host thread starts before the game) */
}

/* the port-th controller there is: XInput's in their order, then PlayStation ones */
static int pad_who[2] = { -1, -1 };        /* which that was at the last reading: 0-3 XInput's, 4 and up ps[] */
static int pad_get(int port, xi_state *s)
{
    static DWORD tried[4];
    static int there[4];
    DWORD now = GetTickCount();
    int i, n = 0;
    for (i = 0; i < 4 && xi_get_state; i++) {
        /* (asking for a controller that is not there is slow: such a place is asked again every two seconds) */
        if (!there[i] && tried[i] && now - tried[i] < 2000)
            continue;
        tried[i] = now ? now : 1;
        there[i] = xi_get_state((DWORD)i, s) == 0;
        if (there[i] && n++ == port) {
            if (port >= 0 && port < 2) pad_who[port] = i;
            return 1;
        }
    }
    for (i = 0; i < PS_MAX; i++)
        if (ps[i].live && n++ == port) {
            *s = ps[i].st;
            if (port >= 0 && port < 2) pad_who[port] = 4 + i;
            return 1;
        }
    if (port >= 0 && port < 2) pad_who[port] = -1;
    return 0;
}

/* Vibration (dw2_host_api.rumble): the motors of the controller the port's pad is read from. An XInput
   controller has the same two (XInputSetState). A PlayStation one takes an output report: by USB the short one
   with only the motors marked as set (a DUALSHOCK 4's report 5, a DualSense's report 2), so its lights stay as
   they are. By Bluetooth the reports carry a checksum and are not sent here: no vibration there. */
static int rumble_now[2][2];
static void ps_rumble(ps_pad *p, int small, int large)
{
    unsigned char r[64];
    OVERLAPPED ov;
    DWORD n = 0, len;
    if (!p->h || p->bt)
        return;
    memset(r, 0, sizeof r);
    if (p->kind == 1) {                     /* DUALSHOCK 4, USB */
        r[0] = 0x05; r[1] = 0x01;           /* (bit 0: the motors are set; the light bar's bits stay clear) */
        r[4] = (unsigned char)(small ? 255 : 0); r[5] = (unsigned char)large;
        len = 32;
    } else {                                /* DualSense, USB */
        r[0] = 0x02; r[1] = 0x03;           /* the motors, as plain vibration */
        r[3] = (unsigned char)(small ? 255 : 0); r[4] = (unsigned char)large;
        len = 48;
    }
    memset(&ov, 0, sizeof ov);
    ov.hEvent = CreateEventA(0, TRUE, FALSE, 0);
    if (!ov.hEvent)
        return;
    if (!WriteFile(p->h, r, len, &n, &ov) && GetLastError() == ERROR_IO_PENDING)
        if (WaitForSingleObject(ov.hEvent, 20) != WAIT_OBJECT_0)
            CancelIoEx(p->h, &ov);
    CloseHandle(ov.hEvent);
}

void input_rumble(int port, int small, int large)
{
    int who;
    if (port < 0 || port > 1)
        return;
    small = small != 0;
    large = large < 0 ? 0 : large > 255 ? 255 : large;
    if (rumble_now[port][0] == small && rumble_now[port][1] == large)
        return;
    rumble_now[port][0] = small; rumble_now[port][1] = large;
    who = pad_who[port];
    sig_host_enter();                       /* (the game thread takes no signal inside the driver) */
    if (who >= 0 && who < 4 && xi_set_state) {
        xi_vibration v;
        v.left = (WORD)(large * 257);
        v.right = (WORD)(small ? 0xb000 : 0);        /* (the light motor is fierce at full speed on most pads) */
        xi_set_state((DWORD)who, &v);
    } else if (who >= 4 && who < 4 + PS_MAX) {
        ps_rumble(&ps[who - 4], small, large);
    }
    sig_host_leave();
}

/* the program ends, or its window is left: nothing goes on shaking */
void input_rumble_off(void)
{
    input_rumble(0, 0, 0);
    input_rumble(1, 0, 0);
}

void input_init(void)
{
    static const char *dlls[3] = { "xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll" };
    int i;
    for (i = 0; i < 3 && !xi_get_state; i++) {
        HMODULE m = LoadLibraryA(dlls[i]);
        if (m) {
            xi_get_state = (xi_get_state_t)GetProcAddress(m, "XInputGetState");
            xi_set_state = (xi_set_state_t)GetProcAddress(m, "XInputSetState");
        }
    }
    host_log(xi_get_state ? "controllers: XInput, and PlayStation controllers" : "controllers: no XInput; PlayStation controllers and the keyboard");
    ps_init();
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
    if (port >= 0 && port < 2 && pad_get(port, &s)) {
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
        if (pad_get(0, &s))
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
