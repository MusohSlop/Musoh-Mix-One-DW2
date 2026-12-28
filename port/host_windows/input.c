/* port/host_windows/input.c: the pad (Windows program).

   dw2_host->pad reports a DualShock 2 to the port's scePadRead (port/src/services.c): button bits (bit set =
   pressed; select l3 r3 start up right down left l2 r2 l1 r1 triangle circle cross square from bit 0) and the
   two sticks (right x, right y, left x, left y; 0x80 is the centre, 0 is left or up).

   Port 1 is the selected controller and the keyboard together. Port 2 is the next controller.
   XInput includes Steam Input. PlayStation, Nintendo Switch and dual-stick Steam Controllers can also use HID directly.
   With more than one controller there, the one being used is player one's (pad_choose).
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
#include "dw2_prompts.h"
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
/* XInput 1.4 optionally identifies Steam's virtual controllers by VID/PID. */
typedef struct { BYTE base[20]; WORD vendor, product, version, reserved; DWORD slot; } xi_caps_ex;
typedef DWORD (WINAPI *xi_caps_ex_t)(DWORD, DWORD, DWORD, xi_caps_ex *);
static xi_caps_ex_t xi_caps;

#include "steam_pad.h"
enum { STEAM_AUTO, STEAM_DIRECT, STEAM_XINPUT };
static int steam_mode, steam_launch;

/* ---------------------------------------------------------------- PlayStation controllers

   A DUALSHOCK 4 or a DualSense is not an XInput controller: Windows shows it as a plain HID device. It is read
   here directly, by USB or Bluetooth, and handed on in XInput's form, so the bindings, the sticks and everything
   after are the same for it: cross is A, circle B, square X, triangle Y, L1 and R1 the shoulders, L2 and R2 the
   triggers, OPTIONS is START and SHARE or CREATE is BACK.

   The reports (their first byte is the report's number):
     DUALSHOCK 4      01 (USB, and Bluetooth until asked for more), 11 (Bluetooth, two bytes further on):
                      left x, left y, right x, right y, the hat and the four signs, the shoulders and the rest,
                      PS and the touch pad, L2, R2
     DualSense, USB   01: left x, left y, right x, right y, L2, R2, a counter, the hat and the signs, the rest
     DualSense, BT    31: the same one byte further on; or 01 in the DUALSHOCK 4's short form
   Steam Input can offer the same device through XInput. Prefer its configured layout when its
   original vendor and product are known. For other mappers, allow time for a matching XInput press.

   Nintendo Switch controllers (switch_pad.h) are plain HID devices too, and handed on the same way: the bottom face
   button (B) is A here, so cross. A left and a right Joy-Con are one controller, on the left one's slot. */
#include "switch_pad.h"
#include <setupapi.h>
#define PS_MAX 4
#define SW_FIRST (PS_MAX + 8)            /* reserve room for two four-slot receivers */
#define HID_MAX (SW_FIRST + 8)           /* Switch: four pairs of Joy-Cons */
#define TRITON 3
#define SWITCH 4
typedef struct {
    HANDLE h;
    OVERLAPPED ov;
    unsigned char buf[600];
    DWORD len;
    int kind, bt, pending;                /* 1 DUALSHOCK 4, 2 DualSense, 3 Steam Controller, 4 Switch */
    char path[600];
    xi_state st;
    DWORD received, heartbeat, vibrated, last_motors;
    USHORT output, feature, product;
    int active;
    sw_pad sw;
    int lead;                             /* Switch: the slot this one's state is in (a right Joy-Con of a pair: the left's) */
} hid_pad;
static hid_pad pads[HID_MAX];            /* owned by the HID worker */

/* Only the most recent complete report crosses to the game thread.
   Never hold the lock across a device operation. */
static SRWLOCK report_lock = SRWLOCK_INIT;
static steam_slots steam_devices;
static struct {
    int live;
    xi_state st;
    unsigned int extra;
    USHORT product;
    int form;                             /* dw2_pad_label's */
} reports[HID_MAX];
static volatile LONG steam_motors[HID_MAX];
static volatile LONG pad_who[2] = { -1, -1 }; /* XInput 0..3, then 4 + HID slot */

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

static BOOLEAN (__stdcall *hid_set_feature)(HANDLE, void *, ULONG);

/* a report to a device, from the worker: at most `wait` ms */
static int hid_write(hid_pad *p, const BYTE *out, DWORD size, DWORD wait)
{
    DWORD sent = 0;
    int ok;
    OVERLAPPED ov = {0};
    ov.hEvent = CreateEventA(0, TRUE, FALSE, 0);
    if (!ov.hEvent) return 0;
    ok = WriteFile(p->h, out, size, &sent, &ov);
    if (!ok && GetLastError() == ERROR_IO_PENDING) {
        /* (the write must be over before `ov`, on this stack, goes: cancelled, it ends at once) */
        if (WaitForSingleObject(ov.hEvent, wait) != WAIT_OBJECT_0)
            CancelIoEx(p->h, &ov);
        ok = GetOverlappedResult(p->h, &ov, &sent, TRUE);
    }
    CloseHandle(ov.hEvent);
    return ok;
}

/* Keep intact Joy-Con pairs through a disconnect. Only unmatched halves
   take a new partner, in slot order. A single half is held sideways. */
static void switch_publish(void)
{
    enum { NONE, PRO, PAIR, LEFT_ONLY, RIGHT_ONLY };
    static int shown[HID_MAX];
    static const char *const names[] = { "", "a Pro Controller", "a pair of Joy-Cons", "a left Joy-Con, held sideways",
                                         "a right Joy-Con, held sideways" };
    int mate[HID_MAX] = {0}, layout[HID_MAX] = {0}, i, k;
    for (i = SW_FIRST; i < HID_MAX; i++) {
        if (!pads[i].active || pads[i].sw.type != SW_RIGHT) continue;
        k = pads[i].lead;
        if (k >= SW_FIRST && k < HID_MAX && pads[k].active && pads[k].sw.type == SW_LEFT && !mate[k]) {
            mate[k] = i;
            mate[i] = k;
        }
    }
    for (i = SW_FIRST; i < HID_MAX; i++) {
        if (!pads[i].active || pads[i].sw.type != SW_LEFT || mate[i]) continue;
        for (k = SW_FIRST; k < HID_MAX; k++)
            if (pads[k].active && pads[k].sw.type == SW_RIGHT && !mate[k]) {
                mate[i] = k;
                mate[k] = i;
                break;
            }
    }
    for (i = SW_FIRST; i < HID_MAX; i++) {
        hid_pad *p = &pads[i];
        p->lead = i;
        if (!p->active) continue;
        if (p->sw.type == SW_LEFT) layout[i] = mate[i] ? PAIR : LEFT_ONLY;
        else if (p->sw.type == SW_RIGHT) {
            if (mate[i]) {
                p->lead = mate[i];
                continue;        /* the left slot publishes both halves */
            }
            layout[i] = RIGHT_ONLY;
        } else layout[i] = PRO;
        sw_state(&p->sw, mate[i] ? &pads[mate[i]].sw : 0, &p->st);
    }
    /* Publish the new layout as one snapshot. A game poll must never
       see half of a controller both on its own and as part of a pair. */
    AcquireSRWLockExclusive(&report_lock);
    for (i = SW_FIRST; i < HID_MAX; i++) {
        reports[i].live = layout[i] != NONE;
        if (!reports[i].live) continue;
        reports[i].extra = 0;
        reports[i].product = pads[i].product;
        reports[i].form = layout[i] == LEFT_ONLY ? 1 : layout[i] == RIGHT_ONLY ? 2 : 0;
        reports[i].st = pads[i].st;
    }
    ReleaseSRWLockExclusive(&report_lock);
    for (i = SW_FIRST; i < HID_MAX; i++) {
        if (layout[i] != shown[i]) {
            if (layout[i]) host_log("controllers: Switch slot %d is %s", i - SW_FIRST + 1, names[layout[i]]);
            else InterlockedExchange(&steam_motors[i], 0);
            shown[i] = layout[i];
        }
    }
}

static void hid_release(int slot)
{
    if (pads[slot].kind == SWITCH) {
        if (pads[slot].active)
            host_log("controllers: a Switch controller stopped (slot %d)", slot - SW_FIRST + 1);
        pads[slot].active = 0;
        pads[slot].last_motors = 0;
        switch_publish();
        return;
    }
    AcquireSRWLockExclusive(&report_lock);
    reports[slot].live = 0;
    ReleaseSRWLockExclusive(&report_lock);
    if (pads[slot].kind == TRITON) {
        if (pads[slot].active) host_log("controllers: Steam Controller disconnected (slot %d)", slot - PS_MAX + 1);
        pads[slot].active = 0;
        pads[slot].heartbeat = pads[slot].last_motors = 0;
        InterlockedExchange(&steam_motors[slot], 0);
    }
}

static void hid_receive(int slot, DWORD len)
{
    hid_pad *p = &pads[slot];
    unsigned int extra = 0;
    if (p->kind == SWITCH) {
        DWORD now = GetTickCount();
        int got = sw_receive(&p->sw, p->buf, len, now);
        /* (an answer to the set-up of a pad on USB says little of its sticks: it is there from the first full report) */
        if (got == 1 || (got == 2 && p->active)) {
            p->received = now;
            p->active = 1;
            switch_publish();
        }
        return;
    }
    int result = p->kind == TRITON ? steam_parse(p->buf, len, &p->st, &extra) :
                 len && ps_parse(p->kind, p->bt, p->buf, (int)len, &p->st);
    if (result < 0) {
        hid_release(slot);
        return;
    }
    if (!result) return;
    if (p->kind == TRITON) {
        if (!p->active)
            host_log("controllers: Steam Controller by %s, state 0x%02x (slot %d)",
                     p->product == 0x1302 ? "USB" : p->product == 0x1303 ? "Bluetooth" : "Puck",
                     p->buf[0], slot - PS_MAX + 1);
        p->received = GetTickCount();
        p->active = 1;
    }
    AcquireSRWLockExclusive(&report_lock);
    reports[slot].st = p->st;
    reports[slot].extra = extra;
    reports[slot].product = p->product;
    reports[slot].form = p->kind == 2;
    reports[slot].live = 1;
    ReleaseSRWLockExclusive(&report_lock);
}

/* Only a live, assigned, foreground pad should suppress desktop emulation.
   Firmware restores it when the temporary request stops. The rumble
   watchdog is much shorter, so refresh active motors every 40 ms. */
static void steam_service(int slot, DWORD now)
{
    hid_pad *p = &pads[slot];
    if (!p->active) return;
    if (now - p->received > 1000) {
        hid_release(slot);
        return;
    }
    int selected = video_focused && (pad_who[0] == 4 + slot || pad_who[1] == 4 + slot);
    if (!selected) p->heartbeat = 0;
    if (selected && hid_set_feature && p->feature >= 6 && p->feature <= 64 &&
        (!p->heartbeat || now - p->heartbeat >= 2000)) {
        BYTE feature[64] = { 1, 0x87, 3, 9, 0, 0 };
        if (!hid_set_feature(p->h, feature, p->feature) && !p->heartbeat)
            host_log("controllers: Steam Controller desktop mapping request failed (%lu)", GetLastError());
        p->heartbeat = now ? now : 1;
    }
    DWORD motors = selected ? (DWORD)steam_motors[slot] : 0;
    if (p->output >= 10 && p->output <= 64 &&
        (motors != p->last_motors || (motors && now - p->vibrated >= 40))) {
        BYTE out[64];
        steam_rumble_report(out, p->output, motors);
        hid_write(p, out, p->output, 10);
        p->vibrated = now;
        p->last_motors = motors;
    }
}

static void switch_open(hid_pad *p)
{
    /* Switch USB reports are padded to 64 bytes. Bluetooth can
       advertise the 49-byte report or a larger maximum. */
    p->bt = p->len != 64;
    sw_start(&p->sw, switch_product(0x057e, p->product), !p->bt);
    if (!p->output) p->sw.step = SW_READY; /* read only, no setup or motors */
}

/* the Switch controllers: the set-up, then the motors, which run on for a moment only and so are told again while they
   are to run. 1 while the set-up waits for an answer. */
static int switch_service(int slot, DWORD now)
{
    hid_pad *p = &pads[slot];
    BYTE out[128];
    DWORD n = 0, motors = 0;
    if (p->active && p->sw.had && p->sw.step == SW_READY && now - p->received > 2000) {
        hid_release(slot);                          /* (out of reach: a full report comes every 15 ms) */
        p->sw.full = now - 3000;
    }
    if (p->output < 49 || p->output > sizeof out) return 0;
    if (p->sw.step == SW_READY && video_focused && (pad_who[0] == 4 + p->lead || pad_who[1] == 4 + p->lead))
        motors = (DWORD)steam_motors[p->lead];
    if (p->active && p->sw.step == SW_READY &&
        (motors != p->last_motors || (motors && now - p->vibrated >= 50))) {
        n = sw_rumble_report(&p->sw, out, p->output, motors);
        p->vibrated = now;
        p->last_motors = motors;
    } else {
        n = sw_service(&p->sw, now, out, p->output);
    }
    if (n) hid_write(p, out, n, 30);
    return p->sw.step != SW_READY;
}

static void hid_close(int slot)
{
    hid_pad *p = &pads[slot];
    hid_release(slot);
    CancelIo(p->h);
    CloseHandle(p->h);
    CloseHandle(p->ov.hEvent);
    p->h = 0;
    p->pending = 0;
    if (p->kind != TRITON) host_log("controllers: a %s controller is gone", p->kind == SWITCH ? "Switch" : "PlayStation");
}

/* Enumerate on the existing device worker. Steam's optional metadata
   distinguishes "virtual Xbox" from "virtual Steam Controller" even
   when XInput gives both exactly the same VID/PID. */
static void steam_scan(void)
{
    UINT count = 0;
    steam_slots slots = {0};
    if (GetRawInputDeviceList(NULL, &count, sizeof(RAWINPUTDEVICELIST)) == (UINT)-1) return;
    if (count) {
        RAWINPUTDEVICELIST *devices = calloc(count, sizeof *devices);
        if (!devices) return;
        UINT n = GetRawInputDeviceList(devices, &count, sizeof *devices);
        if (n == (UINT)-1) { free(devices); return; }
        for (UINT i = 0; i < n; i++) {
            if (devices[i].dwType != RIM_TYPEHID) continue;
            RID_DEVICE_INFO info = {0};
            UINT size = info.cbSize = sizeof info;
            HANDLE h = devices[i].hDevice;
            if (GetRawInputDeviceInfoA(h, RIDI_DEVICEINFO, &info, &size) == (UINT)-1 ||
                info.hid.dwVendorId != 0x28de || info.hid.dwProductId != 0x11ff) continue;
            char name[MAX_PATH] = {0};
            size = sizeof name - 1;
            if (GetRawInputDeviceInfoA(h, RIDI_DEVICENAME, name, &size) != (UINT)-1)
                steam_identify(&slots, name);
        }
        free(devices);
    }
    AcquireSRWLockExclusive(&report_lock);
    steam_slots old = steam_devices;
    steam_devices = slots;
    ReleaseSRWLockExclusive(&report_lock);
    if (old.mapped != slots.mapped || old.triton != slots.triton)
        host_log("controllers: Steam Input slot mask 0x%x, Steam Controller mask 0x%x", slots.mapped, slots.triton);
}

static void hid_scan(void)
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
        int k, slot, kind, writable = 1;
        detail.d.cbSize = sizeof detail.d;
        if (!SetupDiGetDeviceInterfaceDetailA(set, &item, &detail.d, sizeof detail, 0, 0))
            continue;
        for (k = 0; k < HID_MAX; k++) {
            if (pads[k].h && !lstrcmpiA(pads[k].path, detail.d.DevicePath))
                break;
        }
        if (k < HID_MAX) continue;
        h = CreateFileA(detail.d.DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING,
                        FILE_FLAG_OVERLAPPED, 0);
        if (h == INVALID_HANDLE_VALUE && (strstr(detail.d.DevicePath, "28de") || strstr(detail.d.DevicePath, "28DE") ||
                                          strstr(detail.d.DevicePath, "057e") || strstr(detail.d.DevicePath, "057E"))) {
            writable = 0;
            h = CreateFileA(detail.d.DevicePath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING,
                            FILE_FLAG_OVERLAPPED, 0);
        }
        if (h == INVALID_HANDLE_VALUE)
            continue;
        attr.size = sizeof attr;
        memset(caps, 0, sizeof caps);
        if (!hid_attributes(h, &attr) || (attr.vendor != 0x054c && attr.vendor != 0x28de && attr.vendor != 0x057e) ||
            !hid_preparsed(h, &pp) || hid_caps(pp, caps) < 0 || caps[2] < 10 || caps[2] > sizeof pads[0].buf) {
            if (pp) hid_free(pp);
            CloseHandle(h);
            continue;
        }
        hid_free(pp);
        kind = 0;
        if (attr.vendor == 0x054c)
            kind = attr.product == 0x05c4 || attr.product == 0x09cc || attr.product == 0x0ba0 ? 1 :
                   attr.product == 0x0ce6 || attr.product == 0x0df2 ? 2 : 0;
        else if (steam_mode != STEAM_XINPUT && steam_collection(attr.vendor, attr.product, caps))
            kind = TRITON;
        else if (switch_product(attr.vendor, attr.product) && caps[1] == 1)     /* (a joystick or a game pad) */
            kind = SWITCH;
        int limit = kind == TRITON ? SW_FIRST : kind == SWITCH ? HID_MAX : PS_MAX;
        for (slot = kind == TRITON ? PS_MAX : kind == SWITCH ? SW_FIRST : 0; slot < limit && pads[slot].h; slot++) {}
        if (!kind || slot == limit) {
            CloseHandle(h);
            continue;
        }
        hid_pad *p = &pads[slot];
        memset(p, 0, sizeof *p);
        p->ov.hEvent = CreateEventA(0, TRUE, FALSE, 0);
        if (!p->ov.hEvent) {
            CloseHandle(h);
            continue;
        }
        p->len = caps[2];
        p->output = writable ? caps[3] : 0;
        p->feature = writable ? caps[4] : 0;
        p->kind = kind;
        p->product = attr.product;
        p->bt = caps[2] > 64;
        lstrcpynA(p->path, detail.d.DevicePath, sizeof p->path);
        p->h = h;
        if (kind == TRITON)
            host_log("controllers: Steam Controller HID %04x slot %d ready%s", attr.product, slot - PS_MAX + 1,
                     writable ? "" : " (read only)");
        else if (kind == SWITCH) {
            switch_open(p);
            host_log("controllers: Switch controller %04x by %s (slot %d)%s", attr.product, p->bt ? "Bluetooth" : "USB",
                     slot - SW_FIRST + 1, p->output ? "" : " (read only)");
        } else
            host_log("controllers: %s by %s", kind == 1 ? "DUALSHOCK 4" : "DualSense", p->bt ? "Bluetooth" : "USB");
    }
    SetupDiDestroyDeviceInfoList(set);
}

static DWORD WINAPI hid_thread(void *arg)
{
    DWORD scanned = 0;
    int first = 0;
    (void)arg;
    for (;;) {
        HANDLE ev[HID_MAX];
        int who[HID_MAX], n = 0, k, again = 0, asking = 0;
        DWORD got, now = GetTickCount();
        if (!scanned || now - scanned > 2000) {
            scanned = now ? now : 1;
            if (steam_launch) steam_scan();
            hid_scan();
        }
        for (k = 0; k < HID_MAX; k++) {
            int slot = (first + k) % HID_MAX;
            hid_pad *p = &pads[slot];
            if (!p->h)
                continue;
            if (p->kind == TRITON) steam_service(slot, GetTickCount());
            if (p->kind == SWITCH) asking |= switch_service(slot, GetTickCount());
            if (!p->pending) {
                ResetEvent(p->ov.hEvent);
                if (ReadFile(p->h, p->buf, p->len, &got, &p->ov)) {
                    hid_receive(slot, got);
                    again = 1;
                    continue;
                }
                if (GetLastError() != ERROR_IO_PENDING) {
                    hid_close(slot);
                    continue;
                }
                p->pending = 1;
            }
            who[n] = slot;
            ev[n++] = p->ov.hEvent;
        }
        if (!n) {
            if (!again) Sleep(250);
            continue;
        }
        got = WaitForMultipleObjects((DWORD)n, ev, FALSE, again ? 0 : asking ? 10 : 250);
        if (got < WAIT_OBJECT_0 + (DWORD)n) {
            int slot = who[got - WAIT_OBJECT_0];
            hid_pad *p = &pads[slot];
            first = (slot + 1) % HID_MAX;
            DWORD len = 0;
            p->pending = 0;
            if (!GetOverlappedResult(p->h, &p->ov, &len, FALSE))
                hid_close(slot);
            else
                hid_receive(slot, len);
        }
    }
    return 0;
}

static void hid_init(void)
{
    HMODULE m = LoadLibraryA("hid.dll");
    if (m) {
        hid_attributes = (void *)GetProcAddress(m, "HidD_GetAttributes");
        hid_guid = (void *)GetProcAddress(m, "HidD_GetHidGuid");
        hid_preparsed = (void *)GetProcAddress(m, "HidD_GetPreparsedData");
        hid_free = (void *)GetProcAddress(m, "HidD_FreePreparsedData");
        hid_caps = (void *)GetProcAddress(m, "HidP_GetCaps");
        hid_set_feature = (void *)GetProcAddress(m, "HidD_SetFeature");
    }
    if (hid_attributes && hid_guid && hid_preparsed && hid_free && hid_caps)
        CreateThread(0, 64 << 10, hid_thread, 0, 0, 0);
}

static int first_slot(unsigned mask)
{
    for (int i = 0; i < 4; i++)
        if (mask & (1u << i)) return i;
    return -1;
}

/* The game reads only port zero. Steam can translate *both* an idle
   Xbox pad and the Steam Controller to virtual XInput devices. Select
   one whole state, including its rumble target. Never merge players.
   Remember the last pad used across neutral frames. Ordinary stick
   drift, packet counters and reserved Guide bits must not take it back. */
static int xi_primary(const xi_state xi[4], unsigned live, unsigned mapped, unsigned triton)
{
    static int owner = -1;
    unsigned pressed = 0, moved = 0;
    if (!steam_launch && !mapped) {
        owner = -1;
        return first_slot(live);
    }
    if (owner >= 0 && !(live & (1u << owner))) owner = -1;
    for (int i = 0; i < 4; i++) {
        unsigned bit = 1u << i;
        if (!(live & bit)) continue;
        const xi_gamepad *p = &xi[i].pad;
        if ((p->buttons & 0xf3ff) || p->lt > 30 || p->rt > 30) pressed |= bit;
        if (abs(p->lx) > 16000 || abs(p->ly) > 16000 ||
            abs(p->rx) > 16000 || abs(p->ry) > 16000) moved |= bit;
    }
    unsigned active = pressed ? pressed : moved;
    if (active && (owner < 0 || !(active & (1u << owner))))
        owner = first_slot(active & triton ? active & triton : active);
    return owner >= 0 ? owner : first_slot(triton ? triton : mapped ? mapped : live);
}

/* a controller being used: a button, a trigger, or a stick well away from the middle */
static int pad_active(const xi_state *s, unsigned int extra)
{
    const xi_gamepad *p = &s->pad;
    return (p->buttons & 0xf3ff) || extra || p->lt > 30 || p->rt > 30 || abs(p->lx) > 16000 || abs(p->ly) > 16000 ||
           abs(p->rx) > 16000 || abs(p->ry) > 16000;
}

/* Steam's original device metadata is per slot. A mapped Puck or Xbox
   controller should leave a separate Switch or PlayStation pad usable.
   A Joy-Con pair can be advertised under either half or the charging grip. */
static int mapped_hid(const steam_slots *ids, unsigned mapped, int slot)
{
    unsigned vendor = slot < PS_MAX ? 0x054c : 0x057e;
    unsigned product = reports[slot].product;
    for (int i = 0; i < 4; ++i) {
        if (!(mapped & (1u << i)) || ids->vendor[i] != vendor) continue;
        if (ids->product[i] == product) return 1;
        if (vendor == 0x057e && product != 0x2009 && ids->product[i] != 0x2009 &&
            switch_product(vendor, ids->product[i])) return 1;
    }
    return 0;
}

/* A Steam slot can be named for either Joy-Con in a pair. Prefer the
   live pair's layout unless Steam presents both halves independently.
   The caller holds report_lock. */
static int mapped_form(const steam_slots *ids, unsigned mapped, int who)
{
    int form = dw2_vendor_form(ids->vendor[who], ids->product[who]);
    if (!form || ids->vendor[who] != 0x057e) return form;
    for (int i = 0; i < 4; i++) {
        if (!(mapped & (1u << i)) || ids->vendor[i] != 0x057e) continue;
        int side = dw2_vendor_form(ids->vendor[i], ids->product[i]);
        if (side && side != form) return form;
    }
    for (int i = SW_FIRST; i < HID_MAX; i++)
        if (reports[i].live && !reports[i].form &&
            (reports[i].product == 0x2006 || reports[i].product == 0x200e))
            return 0;       /* the left slot or charging grip reports the whole pair */
    return form;
}

/* Keep the last controller used even if an idle controller appears ahead
   of it. Only a new press or a deliberate stick movement can take over.
   For an unidentified XInput device, wait briefly for a mapper's copy. */
static int pad_choose(const int *cand, int n, unsigned int active, int ambiguous, DWORD now)
{
    static int chosen = -1;
    static unsigned int was;
    static DWORD since[4 + HID_MAX];
    unsigned int pressed = active & ~was;
    int i, cur = -1, xi_on = 0, take = -1;
    for (i = 0; i < n; i++) {
        if (cand[i] == chosen) cur = i;
        if (cand[i] < 4 && active >> cand[i] & 1) xi_on = 1;
        if (pressed & (1u << cand[i])) since[cand[i]] = now;
    }
    was = active;
    if (!n) return chosen = -1;
    if (cur < 0) { cur = 0; chosen = -1; }          /* (-1: whichever is first) */
    if (active & (1u << cand[cur])) {
        /* A button already held on the fallback when the owner unplugged
           is still usable. Only a fresh press changes the preference. */
        if (pressed & (1u << cand[cur])) chosen = cand[cur];
        return cand[cur];
    }
    for (i = 0; i < n && take < 0; i++) {
        int who = cand[i], copy = who >= 4 && (who < 4 + PS_MAX || who >= 4 + SW_FIRST);
        if (i == cur || !(active >> who & 1) || now - since[who] > 1000) continue;
        if (copy && (xi_on || (ambiguous && now - since[who] < 50))) continue;
        take = i;
    }
    if (take < 0) return cand[cur];
    return chosen = cand[take];
}

/* what the prompts need of the controller player one uses */
static struct { int kind, form; } pad_is[2];

/* A live direct pad takes precedence outside Steam. Under Steam prefer
   the configured layout and do not deliver a second copy through HID. */
static int pad_get(int port, xi_state *s, unsigned int *extra)
{
    static DWORD tried[4], identified[4];
    static unsigned live, virtuals, physical, previous;
    xi_state xi[4];
    DWORD now = GetTickCount();
    int i, n = 0, who = -1, cand[4 + HID_MAX];
    static int first = -1;
    unsigned int active = 0;
    *extra = 0;
    if (port < 0 || port > 1) return 0;
    AcquireSRWLockShared(&report_lock);
    steam_slots ids = steam_devices;
    ReleaseSRWLockShared(&report_lock);
    unsigned arrived = ids.mapped & ~previous;
    previous = ids.mapped;
    for (i = 0; i < 4 && xi_get_state; i++) {
        unsigned bit = 1u << i;
        /* (asking for a controller that is not there is slow: such a place is asked again every two seconds) */
        if (!(live & bit) && !(arrived & bit) && tried[i] && now - tried[i] < 2000)
            continue;
        tried[i] = now ? now : 1;
        if (xi_get_state((DWORD)i, &xi[i])) {
            if (live & bit) host_log("controllers: XInput slot %d disconnected", i);
            live &= ~bit;
            virtuals &= ~bit;
            physical &= ~bit;
            continue;
        }
        if (xi_caps && (!(live & bit) || (arrived & bit) ||
                        (!((physical | virtuals) & bit) && now - identified[i] >= 2000))) {
            xi_caps_ex caps = {0};
            identified[i] = now;
            virtuals &= ~bit;
            physical &= ~bit;
            if (!xi_caps(1, i, 0, &caps) && caps.vendor && caps.product) {
                if (caps.vendor == 0x28de && caps.product == 0x11ff)
                    virtuals |= bit;
                else if (caps.vendor != 0x28de && !(caps.vendor == 0x045e && caps.product == 0x028e))
                    physical |= bit;  /* a plain Xbox 360 identity can also be emulated */
            }
        }
        if (!(live & bit)) host_log("controllers: %s slot %d connected",
                                    (virtuals | ids.mapped) & bit ? "Steam Input" : "XInput", i);
        live |= bit;
    }
    unsigned mapped = (virtuals | ids.mapped) & live;
    /* A mapped Xbox controller must not hide a distinct, live Puck.
       If Steam supplies no per-device identity, protect its layout. */
    unsigned other = ids.mapped & ~ids.triton;
    unsigned possible_copy = (mapped | (steam_launch ? live & ~physical : 0)) & ~other;
    AcquireSRWLockShared(&report_lock);
    if (steam_mode == STEAM_DIRECT || (steam_mode == STEAM_AUTO && !possible_copy)) {
        for (i = PS_MAX; i < SW_FIRST; i++)
            if (reports[i].live) cand[n++] = i + 4;
    }
    unsigned available = n ? live & ~(mapped & ~other) : live;
    int primary = xi_primary(xi, available, mapped & available, ids.triton & available);
    if (primary >= 0) cand[n++] = primary;
    for (i = 0; i < 4; i++)
        if (i != primary && (available & (1u << i))) cand[n++] = i;
    /* If Steam does not identify a virtual controller, protect its layout
       until the raw device list is available. Never publish the same pad
       on the second port while the first port uses its mapped buttons. */
    unsigned unnamed = available & ~ids.mapped & ~physical;
    if (!steam_launch || !unnamed) {
        for (i = 0; i < HID_MAX; i++)
            if (reports[i].live && (i < PS_MAX || i >= SW_FIRST) && !mapped_hid(&ids, mapped, i))
                cand[n++] = i + 4;
    }
    if (!port) {
        for (i = 0; i < n; i++)
            if (cand[i] < 4 ? pad_active(&xi[cand[i]], 0) :
                              pad_active(&reports[cand[i] - 4].st, reports[cand[i] - 4].extra)) active |= 1u << cand[i];
        who = first = pad_choose(cand, n, active, unnamed != 0, now);
    } else {
        for (i = 0; i < n && cand[i] == first; i++) {}
        if (i < n) who = cand[i];
    }
    if (who >= 4) {
        pad_is[port].kind = who < 4 + PS_MAX ? DW2_PROMPT_PS : who < 4 + SW_FIRST ? DW2_PROMPT_STEAM : DW2_PROMPT_SWITCH;
        pad_is[port].form = reports[who - 4].form;
    } else if (who >= 0) {
        pad_is[port].kind = ids.mapped & (1u << who) ? dw2_vendor_kind(ids.vendor[who]) : DW2_PROMPT_XBOX;
        pad_is[port].form = mapped_form(&ids, mapped, who);
    }
    if (who >= 4) {
        *s = reports[who - 4].st;
        *extra = reports[who - 4].extra;
    } else if (who >= 0) {
        *s = xi[who];
    }
    ReleaseSRWLockShared(&report_lock);
    if (who != pad_who[port]) {
        input_rumble(port, 0, 0);
        InterlockedExchange(&pad_who[port], who);
        if (who < 0)
            host_log("controllers: player %d has no assigned gamepad", port + 1);
        else if (who >= 4 + SW_FIRST)
            host_log("controllers: player %d using Switch slot %d", port + 1, who - 4 - SW_FIRST + 1);
        else if (who >= 4 + PS_MAX)
            host_log("controllers: player %d using Steam Controller directly", port + 1);
        else if (who < 4)
            host_log("controllers: player %d using %s slot %d", port + 1,
                     ids.triton & (1u << who) ? "Steam Controller via Steam Input" :
                     mapped & (1u << who) ? "Steam Input" : "XInput", who);
    }
    return who >= 0;
}

/* Vibration (dw2_host_api.rumble): the motors of the controller the port's pad is read from. An XInput
   controller has the same two (XInputSetState). A PlayStation one takes an output report: by USB the short one
   with only the motors marked as set (a DUALSHOCK 4's report 5, a DualSense's report 2), so its lights stay as
   they are. By Bluetooth the reports carry a checksum and are not sent here: no vibration there. The Steam and the
   Switch controllers' motors are set by the worker (steam_service, switch_service). */
static int rumble_now[2][2];
static void ps_rumble(hid_pad *p, int small, int large)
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
        if (WaitForSingleObject(ov.hEvent, 20) != WAIT_OBJECT_0) {
            /* (the write must be over before `ov` and `r`, on this stack, go: cancelled, it ends at once) */
            CancelIoEx(p->h, &ov);
            GetOverlappedResult(p->h, &ov, &n, TRUE);
        }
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
    if (who >= 0 && who < 4 && xi_set_state) {
        xi_vibration v;
        v.left = (WORD)(large * 257);
        v.right = (WORD)(small ? 0xb000 : 0);        /* (the light motor is fierce at full speed on most pads) */
        xi_set_state((DWORD)who, &v);
    } else if (who >= 4 && who < 4 + PS_MAX) {
        ps_rumble(&pads[who - 4], small, large);
    } else if (who >= 4 + PS_MAX && who < 4 + HID_MAX) {
        InterlockedExchange(&steam_motors[who - 4], (LONG)(large * 257u | (small ? 0xb0000000u : 0)));
    }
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
    char mode[16] = {0};
    int i;
    DWORD len = GetEnvironmentVariableA("DW2_STEAM_CONTROLLER", mode, sizeof mode);
    if (len && len < sizeof mode) {
        if (!lstrcmpiA(mode, "direct")) steam_mode = STEAM_DIRECT;
        if (!lstrcmpiA(mode, "xinput")) steam_mode = STEAM_XINPUT;
    }
    steam_launch = GetEnvironmentVariableA("SteamGameId", NULL, 0) != 0 ||
                   GetEnvironmentVariableA("SteamAppId", NULL, 0) != 0;
    for (i = 0; i < 3 && !xi_get_state; i++) {
        HMODULE m = LoadLibraryA(dlls[i]);
        if (m) {
            xi_get_state = (xi_get_state_t)GetProcAddress(m, "XInputGetState");
            xi_set_state = (xi_set_state_t)GetProcAddress(m, "XInputSetState");
            if (!i) xi_caps = (xi_caps_ex_t)GetProcAddress(m, MAKEINTRESOURCEA(108));
        }
    }
    host_log("controllers: %sPlayStation and Switch HID, Steam Controller %s%s",
             xi_get_state ? "XInput, " : "", steam_mode == STEAM_DIRECT ? "direct" :
             steam_mode == STEAM_XINPUT ? "XInput only" : "auto", steam_launch ? " (Steam launch)" : "");
    hid_init();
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

static dw2_last_used used;               /* the device player one used last (input_prompt) */
static int prompt_style;                 /* DW2_OPT_PROMPTS */

int input_pad(int port, unsigned int *buttons, unsigned char sticks[4])
{
    unsigned int b = 0, extra, word = 0, keys = 0;
    int present = 0, i;
    xi_state s = {0};
    bind_init();
    sticks[0] = sticks[1] = sticks[2] = sticks[3] = 0x80;
    if (capture >= 0)
        return port == 0;                 /* a new binding is being pressed: not the game's business */
    if (port >= 0 && port < 2 && pad_get(port, &s, &extra)) {
        unsigned int w = word = pad_word(&s) | extra;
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
                if (key_bind[i] && down(key_bind[i])) { b |= 1u << i; keys |= 1u << i; }
            if (down('A')) { sticks[2] = 0x00; keys |= 1u << 16; }
            if (down('D')) { sticks[2] = 0xff; keys |= 1u << 17; }
            if (down('W')) { sticks[3] = 0x00; keys |= 1u << 18; }
            if (down('S')) { sticks[3] = 0xff; keys |= 1u << 19; }
        }
        dw2_prompt_watch(&used, pad_who[0] + 1, word & ~0x0c00u, s.pad.lx, s.pad.ly, s.pad.rx, s.pad.ry, keys);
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
    static const char *const names[] = { "UP", "DOWN", "LEFT", "RIGHT", "START", "BACK", "LS", "RS", "LB", "RB", "10", "11",
                                         "A", "B", "X", "Y", "LT", "RT", "L4", "R4", "L5", "R5", "L PAD", "R PAD" };
    return (unsigned)code < sizeof names / sizeof names[0] ? names[code] : "NONE";
}

/* dw2_host_api.prompt */
int input_prompt(int button, char *text, int size)
{
    static struct { int kind, form; unsigned char key[16], pad[16]; } shown;
    static int changes;
    int here = pad_who[0] >= 0, kind = dw2_prompt_kind(&used, prompt_style, here ? pad_is[0].kind : 0);
    int form = here && kind == pad_is[0].kind ? pad_is[0].form : 0;
    bind_init();
    if (button < 0) {
        if (kind != shown.kind || form != shown.form || memcmp(shown.key, key_bind, 16) || memcmp(shown.pad, pad_bind, 16)) {
            shown.kind = kind;
            shown.form = form;
            memcpy(shown.key, key_bind, 16);
            memcpy(shown.pad, pad_bind, 16);
            changes = (changes + 1) & 0xffff;
        }
        return kind | changes << 8;
    }
    if (button > 15 || !text || size < 1) return -1;
    *text = 0;
    if (kind != DW2_PROMPT_KEYS) {
        snprintf(text, (size_t)size, "%s", dw2_pad_label(kind, form, pad_bind[button]));
        return pad_bind[button];
    }
    if (!key_bind[button]) return -1;
    switch (key_bind[button]) {
    case VK_UP: snprintf(text, (size_t)size, "^"); break;
    case VK_DOWN: snprintf(text, (size_t)size, "v"); break;
    case VK_LEFT: snprintf(text, (size_t)size, "<"); break;
    case VK_RIGHT: snprintf(text, (size_t)size, ">"); break;
    default: key_name(key_bind[button], text, size);
    }
    return 256 + key_bind[button];
}

int input_prompt_style(int set)          /* DW2_OPT_PROMPTS: -1 reads it */
{
    if (set >= 0) prompt_style = set > DW2_PROMPTS_MAX ? 0 : set;
    return prompt_style;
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
        unsigned int w = 0, extra;
        int vk, any = 0, i;
        if (capture < 0)
            return 1;
        if (pad_get(0, &s, &extra))
            w = pad_word(&s) | extra;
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
        for (i = 0; i < 24; i++)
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

/* dw2.ini: the three lines, and reading them back */
int input_settings_text(char *out, int size)
{
    int n, i;
    bind_init();
    n = snprintf(out, (size_t)size, "; prompts: the buttons shown in the game's texts: auto (of the controller or keyboard you used last),\r\n"
                                    ";          playstation, xbox, switch, steam, keyboard, or original (as on the PS2)\r\n"
                                    "prompts=%s\r\n", dw2_prompts_name(prompt_style));
    n += snprintf(out + n, (size_t)(size - n), "; keys, buttons: the key and the controller button of each pad button, in the order select l3 r3\r\n"
                                    "; start up right down left l2 r2 l1 r1 triangle circle cross square. A key is its Windows\r\n"
                                    "; virtual-key number (J is 74, Enter 13, the arrows 37 to 40); a controller button is 0 up,\r\n"
                                    "; 1 down, 2 left, 3 right, 4 start, 5 back, 6 LS, 7 RS, 8 LB, 9 RB, 12 A, 13 B, 14 X, 15 Y,\r\n"
                                    "; 16 LT, 17 RT. Steam Controller: 18 L4, 19 R4, 20 L5, 21 R5, 22/23 left/right pad clicks.\r\n"
                                    "; Delete the two lines for the defaults.\r\nkeys=");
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
    if (!strcmp(key, "prompts"))
        return input_prompt_style(dw2_prompts_parse(val) < 0 ? 0 : dw2_prompts_parse(val)), 1;
    if (!to)
        return 0;
    bind_init();
    for (i = 0; i < 16 && *val; i++) {
        int v = atoi(val);
        if (to == pad_bind ? (v >= 0 && v < 24) : (v >= 0 && v < 255))
            to[i] = (unsigned char)v;
        while (*val && *val != ',') val++;
        if (*val) val++;
    }
    return 1;
}
