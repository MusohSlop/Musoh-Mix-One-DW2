/* Build with MinGW and -Iport/include -lsetupapi. Run without arguments
   for deterministic tests or --probe for passive device discovery. */
#include <windows.h>
#include <assert.h>
static int probe;
static DWORD now = 100;
static DWORD test_ticks(void) { return probe ? GetTickCount() : now; }
static int pressed_key;
static SHORT test_key(int key) { return key == pressed_key ? (SHORT)0x8000 : 0; }
static const char *names[2];
static int scan_failed;
static UINT test_devices(RAWINPUTDEVICELIST *list, UINT *count, UINT size)
{
    if (probe) return GetRawInputDeviceList(list, count, size);
    assert(size == sizeof *list);
    if (!list) { *count = 2; return 0; }
    if (scan_failed) return (UINT)-1;
    assert(*count >= 2);
    for (int i = 0; i < 2; i++) {
        list[i].dwType = names[i] ? RIM_TYPEHID : RIM_TYPEKEYBOARD;
        list[i].hDevice = (HANDLE)&names[i];
    }
    return 2;
}
static UINT test_device(HANDLE h, UINT what, void *out, UINT *size)
{
    if (probe) return GetRawInputDeviceInfoA(h, what, out, size);
    const char *name = *(const char **)h;
    assert(name);
    if (what == RIDI_DEVICEINFO) {
        RID_DEVICE_INFO *info = out;
        assert(*size == sizeof *info && info->cbSize == *size);
        info->dwType = RIM_TYPEHID;
        info->hid.dwVendorId = 0x28de;
        info->hid.dwProductId = 0x11ff;
        return sizeof *info;
    }
    assert(what == RIDI_DEVICENAME && *size > strlen(name));
    strcpy(out, name);
    return (UINT)strlen(name);
}
#define GetTickCount test_ticks
#define GetAsyncKeyState test_key
#define GetRawInputDeviceList test_devices
#define GetRawInputDeviceInfoA test_device
#include "../host_windows/input.c"
#undef GetRawInputDeviceInfoA
#undef GetRawInputDeviceList
#undef GetTickCount
#undef GetAsyncKeyState
#include <stdarg.h>

volatile int video_focused;
static int shots, saved, features;
static unsigned connected, virtuals, unknown, caps_queries[4];
static xi_state slots[4];
static xi_vibration motors[4];
void settings_changed(void) { saved++; }
void video_screenshot(void) { shots++; }
void host_log(const char *fmt, ...)
{
    if (probe) {
        va_list ap;
        va_start(ap, fmt);
        vprintf(fmt, ap);
        va_end(ap);
        puts("");
    }
}

static DWORD WINAPI mock_xi(DWORD index, xi_state *s)
{
    assert(index < 4);
    if (!(connected & (1u << index))) return ERROR_DEVICE_NOT_CONNECTED;
    *s = slots[index];
    return ERROR_SUCCESS;
}

static DWORD WINAPI mock_caps(DWORD version, DWORD index, DWORD flags, xi_caps_ex *c)
{
    assert(version == 1 && index < 4 && !flags);
    caps_queries[index]++;
    if (unknown & (1u << index)) return ERROR_NOT_SUPPORTED;
    c->vendor = virtuals & (1u << index) ? 0x28de : 0x045e;
    c->product = virtuals & (1u << index) ? 0x11ff : 0x02ff;
    return ERROR_SUCCESS;
}

static DWORD WINAPI mock_rumble(DWORD index, xi_vibration *v)
{
    assert(index < 4);
    motors[index] = *v;
    return ERROR_SUCCESS;
}

static BOOLEAN __stdcall mock_feature(HANDLE h, void *buf, ULONG n)
{
    static const BYTE expected[64] = {1, 0x87, 3, 9};
    assert(!h && n == sizeof expected && !memcmp(buf, expected, n));
    features++;
    return TRUE;
}

static void state(int slot, BYTE id, DWORD bits)
{
    hid_pad *p = &pads[slot];
    p->kind = TRITON;
    p->product = 0x1304;
    memset(p->buf, 0, sizeof p->buf);
    p->buf[0] = id;
    memcpy(p->buf + 2, &bits, 4);
    hid_receive(slot, 54);
}

static unsigned int buttons(int port)
{
    unsigned int b = 0;
    BYTE sticks[4];
    input_pad(port, &b, sticks);
    return b;
}

static void shortcut_tests(void)
{
    /* The two Raw Input names correspond to the original Xbox controller
       and the Puck, both presented as virtual Xbox 360 controllers. */
    const char *xbox = "\\\\.\\pipe\\HID#VID_045E&PID_028E&IG_00#045E&0B12&0123456789abcdef#0#1234";
    const char *puck = "\\\\.\\pipe\\HID#VID_045E&PID_028E&IG_00#28de&1304&0123456789abcdef#1#1234";
    steam_slots ids = {0};
    steam_identify(&ids, "");
    steam_identify(&ids, "\\\\?\\HID#VID_28DE&PID_1304#X");
    steam_identify(&ids, "bad#id#28DE&1304&0123456789abcdef#4#1");
    steam_identify(&ids, "bad#id#28DE&1304&0123456789abcdef#1");
    steam_identify(&ids, "bad#id#xxxx&1304&0123456789abcdef#1#1");
    assert(!ids.mapped && !ids.triton);

    /* No slot is active at launch. The preferred physical controller
       can be identified before the first press. The raw Puck is holding
       A but Steam has remapped it. Only the mapped button may appear. */
    connected = 0;
    assert(buttons(0) == B_CROSS);
    names[0] = xbox;
    names[1] = puck;
    steam_scan();
    assert(steam_devices.mapped == 3 && steam_devices.triton == 2);
    connected = virtuals = 3;
    memset(slots, 0, sizeof slots);
    assert(!buttons(0) && pad_who[0] == 1);
    assert(!buttons(1) && pad_who[1] == 0);
    slots[1].pad.buttons = 0x8000;
    assert(buttons(0) == B_TRIANGLE && !buttons(1));
    slots[1].pad.buttons = 0;
    /* Steam has mapped only the Xbox. Use the separate live Puck. */
    connected = 1;
    names[1] = NULL;
    scan_failed = 1;
    steam_scan();
    assert(steam_devices.mapped == 3 && steam_devices.triton == 2);
    scan_failed = 0;
    steam_scan();
    assert(steam_devices.mapped == 1 && !steam_devices.triton);
    assert(buttons(0) == B_CROSS && pad_who[0] == 4 + PS_MAX);
    assert(!buttons(1) && pad_who[1] == 0);
    steam_mode = STEAM_XINPUT;
    assert(!buttons(0) && pad_who[0] == 0 && !buttons(1));
    steam_mode = STEAM_AUTO;
    /* A newly advertised slot bypasses the empty-slot poll delay. */
    connected = 3;
    names[1] = puck;
    steam_scan();
    slots[1].pad.rt = 31;
    assert(buttons(0) == B_R2 && pad_who[0] == 1);
    slots[1].pad.rt = 0;
    assert(!buttons(0) && !buttons(1));

    /* No Steam metadata is required for activity routing. Keep the whole
       state with its owner, even with gaps in the set of XInput slots. */
    names[0] = names[1] = NULL;
    steam_scan();
    assert(!steam_devices.mapped && !steam_devices.triton);
    connected = 0;
    assert(buttons(0) == B_CROSS);
    xi_caps = NULL;
    for (int i = 0; i < 4; i++) {
        now += 2010;
        connected = 15;
        memset(slots, 0, sizeof slots);
        slots[i].pad.buttons = 0x1000;
        assert(buttons(0) == B_CROSS && pad_who[0] == i);
        assert(!buttons(1) && pad_who[1] != i);
        slots[i].pad.buttons = 0;
        for (int j = 0; j < 4; j++) {
            slots[j].pad.buttons = 0x400;
            slots[j].pad.lt = 30;
            slots[j].pad.ry = -6000;
        }
        assert(!buttons(0) && pad_who[0] == i);
        slots[(i + 1) % 4].pad.lx = -32768;
        BYTE sticks[4];
        unsigned b = 0;
        assert(input_pad(0, &b, sticks) && !b && !sticks[2] && pad_who[0] == (i + 1) % 4);
        connected = 0;
        assert(buttons(0) == B_CROSS);
    }
    xi_caps = mock_caps;
    connected = 9;
    virtuals = unknown = 8;
    memset(slots, 0, sizeof slots);
    slots[3].pad.buttons = 0x4000;
    now += 2010;
    assert(buttons(0) == B_SQUARE && pad_who[0] == 3 && !buttons(1));
    unsigned previous = caps_queries[3];
    unknown = 0;
    now += 1999;
    assert(buttons(0) == B_SQUARE && caps_queries[3] == previous);
    now++;
    assert(buttons(0) == B_SQUARE && caps_queries[3] == previous + 1);
    connected = 1;
    slots[0].pad.buttons = 0x2000;
    assert(buttons(0) == B_CROSS && buttons(1) == B_CIRCLE);
    connected = 0;
    assert(buttons(0) == B_CROSS);
    connected = virtuals = 1;
    now += 2010;
    assert(buttons(0) == B_CIRCLE && !buttons(1));
}

/* ---- Nintendo Switch controllers: the pad's side of the talk, made up */
static void pack12(BYTE *o, int a, int b) { o[0] = (BYTE)a; o[1] = (BYTE)(a >> 8 | b << 4); o[2] = (BYTE)(b >> 4); }

/* a full report (id 30, or 21 with an answer to fill in after it) */
static DWORD full_report(BYTE *r, BYTE id, DWORD raw, int lx, int ly, int rx, int ry)
{
    memset(r, 0, 64);
    r[0] = id;
    r[2] = 0x8e;
    r[3] = (BYTE)raw; r[4] = (BYTE)(raw >> 8); r[5] = (BYTE)(raw >> 16);
    pack12(r + 6, lx, ly);
    pack12(r + 9, rx, ry);
    return 64;
}

/* what a pad answers to a report; the length, 0 for none */
static DWORD pad_answers(const BYTE *o, BYTE *r, int type)
{
    if (o[0] == 0x80) {
        memset(r, 0, 64);
        r[0] = 0x81; r[1] = o[1];
        return o[1] == 4 ? 0 : 64;
    }
    if (o[0] != 1) return 0;
    full_report(r, 0x21, 0, 2000, 2100, 1900, 2200);
    r[13] = 0x80;
    r[14] = o[10];
    if (o[10] == 2) { r[13] = 0x82; r[17] = (BYTE)type; }
    if (o[10] == 0x10) {
        r[13] = 0x90;
        memcpy(r + 15, o + 11, 5);
        if (o[11] == 0x3d) {                 /* the factory's: the left stick above, centre, below; the right centre first */
            pack12(r + 20, 1500, 1400); pack12(r + 23, 2000, 2100); pack12(r + 26, 1300, 1200);
            pack12(r + 29, 1900, 2200); pack12(r + 32, 1000, 1100); pack12(r + 35, 1600, 1700);
        } else {                             /* the player's: none for the left stick, one for the right */
            memset(r + 20, 0xff, 22);
            r[31] = 0xb2; r[32] = 0xa1;
            pack12(r + 33, 1800, 2300); pack12(r + 36, 1000, 1000); pack12(r + 39, 1500, 1500);
        }
    }
    return 64;
}

/* the whole set-up against such a pad; the reports it took */
static int set_up(sw_pad *s, int type, DWORD size, DWORD *t)
{
    BYTE o[64], r[64];
    int sent = 0;
    while (s->step != SW_READY) {
        DWORD n = sw_service(s, *t, o, size);
        if (n) {
            assert(n == size);
            sent++;
            n = pad_answers(o, r, type);
            if (n) assert(sw_receive(s, r, n, *t) == 2);
        }
        *t += 5;
        assert(*t < 100000000);
    }
    return sent;
}

static int near_to(int a, int b) { return abs(a - b) <= 40; }

static void switch_report_tests(void)
{
    BYTE r[64], o[64];
    sw_pad p, q;
    xi_state x = {0};
    DWORD t = 1000;
    int i;
    assert(switch_product(0x057e, 0x2009) == SW_PRO && switch_product(0x057e, 0x2006) == SW_LEFT &&
           switch_product(0x057e, 0x2007) == SW_RIGHT && !switch_product(0x057e, 0x2010) && !switch_product(0x054c, 0x2009));

    /* USB: the handshake, 3 Mbit, the handshake, no timeout; then six commands */
    static const BYTE want[10][2] = { { 0x80, 2 }, { 0x80, 3 }, { 0x80, 2 }, { 0x80, 4 }, { 1, 2 }, { 1, 0x10 }, { 1, 0x10 },
                                      { 1, 0x48 }, { 1, 0x30 }, { 1, 0x03 } };
    hid_pad usb = { .len = 64, .output = 64, .product = 0x2009 };
    switch_open(&usb);
    assert(!usb.bt && usb.sw.usb && usb.sw.type == SW_PRO);
    p = usb.sw;
    for (i = 0; p.step != SW_READY; t += 5) {
        DWORD n = sw_service(&p, t, o, 64);
        if (!n) continue;
        assert(i < 10 && o[0] == want[i][0] && (o[0] == 0x80 ? o[1] : o[10]) == want[i][1]);
        if (want[i][1] == 3 && o[0] == 1) assert(o[11] == 0x30);
        n = pad_answers(o, r, 3);
        if (n) assert(sw_receive(&p, r, n, t) == 2);
        i++;
    }
    assert(i == 10);
    /* the calibration: the left stick's from the factory, the right one's the player's own */
    assert(p.stick[0].mid[0] == 2000 && p.stick[0].mid[1] == 2100 && p.stick[0].above[0] == 1500 && p.stick[0].below[1] == 1200);
    assert(p.stick[1].mid[0] == 1800 && p.stick[1].mid[1] == 2300 && p.stick[1].above[1] == 1500);
    full_report(r, 0x30, 0, 2000, 2100, 1800, 2300);
    assert(sw_receive(&p, r, 64, t) == 1);
    sw_state(&p, 0, &x);
    assert(!x.pad.lx && !x.pad.ly && !x.pad.rx && !x.pad.ry && !x.pad.buttons && !x.pad.lt && !x.pad.rt);
    full_report(r, 0x30, 0, 3500, 900, 800, 3800);
    sw_receive(&p, r, 64, t);
    sw_state(&p, 0, &x);
    assert(x.pad.lx == 32767 && x.pad.ly == -32767 && x.pad.rx == -32767 && x.pad.ry == 32767);
    full_report(r, 0x30, 0, 4095, 0, 1300, 2300);
    sw_receive(&p, r, 64, t);
    sw_state(&p, 0, &x);
    assert(x.pad.lx == 32767 && x.pad.ly == -32767 && near_to(x.pad.rx, -16383) && !x.pad.ry);

    /* every button of a whole pad: by its place */
    static const struct { DWORD raw, word; } whole[] = {
        { SWB_B, 1u << 12 }, { SWB_A, 1u << 13 }, { SWB_Y, 1u << 14 }, { SWB_X, 1u << 15 }, { SWB_L, 1u << 8 }, { SWB_R, 1u << 9 },
        { SWB_ZL, 1u << 16 }, { SWB_ZR, 1u << 17 }, { SWB_PLUS, 1u << 4 }, { SWB_MINUS, 1u << 5 }, { SWB_LS, 1u << 6 },
        { SWB_RS, 1u << 7 }, { SWB_UP, 1 }, { SWB_DOWN, 2 }, { SWB_LEFT, 4 }, { SWB_RIGHT, 8 }, { SWB_HOME, 0 },
        { SWB_CAPTURE, 0 } };
    for (i = 0; i < (int)(sizeof whole / sizeof whole[0]); i++) {
        full_report(r, 0x30, whole[i].raw, 2000, 2100, 1800, 2300);
        assert(sw_receive(&p, r, 49, t) == 1);
        sw_state(&p, 0, &x);
        assert(pad_word(&x) == whole[i].word);
    }

    /* Bluetooth: no handshake, and the short report until the full ones come */
    hid_pad wireless = { .len = 49, .output = 49, .product = 0x2009 };
    switch_open(&wireless);
    assert(wireless.bt && !wireless.sw.usb && wireless.sw.step == SW_INFO);
    q = wireless.sw;
    wireless.len = 362;
    switch_open(&wireless);
    assert(wireless.bt && wireless.sw.step == SW_INFO);
    wireless.output = 0;
    switch_open(&wireless);
    assert(wireless.sw.step == SW_READY);
    static const BYTE brief[12] = { 0x3f, 0x01, 0x02, 2, 0xff, 0xff, 0x00, 0x80, 0x00, 0x80, 0x00, 0x00 };
    memset(r, 0, sizeof r);
    memcpy(r, brief, 12);
    assert(sw_receive(&q, r, 12, t) == 1);
    sw_state(&q, 0, &x);
    assert(x.pad.buttons == (0x1000 | 0x10 | 0x8) && x.pad.lx == 32767 && x.pad.ly == -1 && !x.pad.rx && x.pad.ry == 32767);
    assert(set_up(&q, 3, 49, &t) == 6);
    /* full reports stop: the set-up is done again after three seconds */
    full_report(r, 0x30, 0, 2000, 2100, 1800, 2300);
    sw_receive(&q, r, 49, t);
    assert(!sw_service(&q, t + 2999, o, 49) && q.step == SW_READY);
    assert(sw_service(&q, t + 3000, o, 49) == 49 && q.step == SW_INFO && o[0] == 1 && o[10] == 2);

    /* The user calibration reply ends at byte 41. Missing tail bytes
       can still contain the previous input report in the HID buffer. */
    sw_start(&q, SW_PRO, 0);
    q.step = SW_USER;
    assert(sw_service(&q, t, o, 49) == 49 && pad_answers(o, r, 3) == 64);
    for (DWORD length = 0; length < 42; length++) {
        assert(!sw_receive(&q, r, length, t));
        assert(q.step == SW_USER && q.stick[1].mid[0] == 2048);
    }
    r[13] = 0;       /* not acknowledged */
    assert(!sw_receive(&q, r, 49, t) && q.step == SW_USER);
    r[13] = 0x90;
    r[17] = 1;       /* unrelated address with the same low 16 bits */
    assert(!sw_receive(&q, r, 49, t) && q.step == SW_USER);
    r[17] = 0;
    assert(sw_receive(&q, r, 42, t) == 2 && q.step == SW_VIBRATE && q.stick[1].mid[0] == 1800);

    /* a pad that answers nothing: each step four times, then left out, and at last only a few new starts */
    sw_start(&q, SW_PRO, 1);
    for (i = 0; t < 1000000; t += 10) if (sw_service(&q, t, o, 64)) i++;
    assert(q.step == SW_READY && i == 4 * (9 * 4 + 1) && q.stick[0].mid[0] == 2048);
    /* damaged calibration, short and foreign reports change nothing */
    memset(r, 0, sizeof r);
    sw_cal_read(&p.stick[0], r, 0);
    memset(r, 0xff, sizeof r);
    sw_cal_read(&p.stick[0], r, 0);
    assert(p.stick[0].mid[0] == 2000);
    r[0] = 0x30;
    assert(!sw_receive(&p, r, 12, t) && !sw_receive(&p, r, 0, t));
    r[0] = 0x63;
    assert(!sw_receive(&p, r, 64, t));

    /* vibration: still, then both motors, in reports numbered one after the other */
    i = p.count;
    assert(sw_rumble_report(&p, o, 64, 0) == 64 && o[0] == 0x10 && o[1] == (i & 15));
    assert(!memcmp(o + 2, "\0\1\x40\x40\0\1\x40\x40", 8) && !o[10] && !o[63]);
    sw_rumble_report(&p, o, 64, 0xb000b4b4u);
    assert(o[1] == ((i + 1) & 15) && memcmp(o + 2, "\0\1\x40\x40", 4) && !memcmp(o + 2, o + 6, 4));
    assert(o[3] <= 0xc8 && (o[5] & 0x7f) <= 0x72);           /* (the wire's largest safe strengths) */
}

static void switch_slot(int slot, int type, DWORD raw, int lx, int ly, int rx, int ry)
{
    hid_pad *p = &pads[slot];
    if (p->kind != SWITCH) {
        DWORD t = now;
        memset(p, 0, sizeof *p);
        p->kind = SWITCH;
        p->product = type == SW_PRO ? 0x2009 : type == SW_LEFT ? 0x2006 : 0x2007;
        sw_start(&p->sw, type, 0);
        set_up(&p->sw, type == SW_PRO ? 3 : type - 1, 49, &t);
        assert(p->sw.type == type);
    }
    hid_receive(slot, full_report(p->buf, 0x30, raw, lx, ly, rx, ry));
}
#define REST 2000, 2100, 1800, 2300

/* Steam can expose a mapped controller while another pad is connected
   directly. Each press must have one owner, even across a layout change. */
static void mixed_controller_tests(void)
{
    static const char puck[] = "\\\\.\\pipe\\HID#VID_045E&PID_028E&IG_00#28de&1304&0123456789abcdef#0#1234";
    static const char pro[]  = "\\\\.\\pipe\\HID#VID_045E&PID_028E&IG_00#057e&2009&0123456789abcdef#0#1234";
    static const char ps5[]  = "\\\\.\\pipe\\HID#VID_045E&PID_028E&IG_00#054c&0ce6&0123456789abcdef#0#1234";
    static const char left[]  = "\\\\.\\pipe\\HID#VID_045E&PID_028E&IG_00#057e&2006&0123456789abcdef#0#1234";
    static const char right[] = "\\\\.\\pipe\\HID#VID_045E&PID_028E&IG_00#057e&2007&0123456789abcdef#0#1234";
    static const char right2[] = "\\\\.\\pipe\\HID#VID_045E&PID_028E&IG_00#057e&2007&0123456789abcdef#1#1234";
    const int a = SW_FIRST;
    char label[32];
    input_prompt_style(0);
    connected = virtuals = 0;
    steam_mode = STEAM_AUTO;
    steam_launch = 1;
    names[0] = names[1] = NULL;
    steam_scan();
    now += 2100;
    assert(!buttons(0) && pad_who[0] == -1);
    memset(slots, 0, sizeof slots);
    names[0] = puck;
    connected = virtuals = 1;
    steam_scan();
    slots[0].pad.buttons = 0x10;
    assert(buttons(0) == B_START && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_STEAM);
    slots[0].pad.buttons = 0;
    switch_slot(a, SW_PRO, 0, REST);
    assert(!buttons(0));
    /* This HID pad cannot be a copy of the mapped Puck. A single tick counts. */
    switch_slot(a, SW_PRO, SWB_B, REST);
    assert(buttons(0) == B_CROSS && pad_who[0] == 4 + a);
    assert(input_prompt(14, label, sizeof label) == 12 && !strcmp(label, "B"));
    switch_slot(a, SW_PRO, 0, REST);
    assert(!buttons(0) && pad_who[0] == 4 + a);
    slots[0].pad.buttons = 0x4000;
    assert(buttons(0) == B_SQUARE && pad_who[0] == 0);
    slots[0].pad.buttons = 0;
    assert(!buttons(0));

    /* Now Steam handles that same Pro Controller. The profile suppresses B,
       then maps it to the left face button. Its unmodified HID state must
       never take over or appear on the other port. */
    names[0] = pro;
    steam_scan();
    switch_slot(a, SW_PRO, SWB_B, REST);
    for (int j = 0; j < 6; j++, now += 25) {
        assert(!buttons(0) && pad_who[0] == 0);
        assert(!buttons(1) && pad_who[1] == -1);
    }
    slots[0].pad.buttons = 0x4000;
    assert(buttons(0) == B_SQUARE && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_SWITCH);
    slots[0].pad.buttons = 0;
    switch_slot(a, SW_PRO, 0, REST);
    assert(!buttons(0));

    /* Steam Input identifies the controller even though the game reads
       XInput. A DualSense has a CREATE button and a Pro pad is separate. */
    names[0] = ps5;
    steam_scan();
    slots[0].pad.buttons = 0x20;
    assert(buttons(0) == B_SELECT && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_PS);
    assert(input_prompt(0, label, sizeof label) == 5 && !strcmp(label, "CREATE"));
    slots[0].pad.buttons = 0;
    assert(!buttons(0));
    switch_slot(a, SW_PRO, SWB_A, REST);
    assert(buttons(0) == B_CIRCLE && pad_who[0] == 4 + a);
    switch_slot(a, SW_PRO, 0, REST);
    assert(!buttons(0));
    hid_release(a);
    pads[a].kind = 0;
    assert(!buttons(0));

    video_focused = 1;
    pressed_key = 'J';
    assert(buttons(0) == B_SQUARE && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_KEYS);
    pressed_key = 0;
    slots[0].pad.buttons = 0x0400;          /* reserved XInput bit */
    slots[0].pad.ly = 6000;
    assert(!buttons(0) && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_KEYS);
    slots[0].pad.buttons = 0x1000;
    assert(buttons(0) == B_CROSS && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_PS);
    video_focused = 0;

    /* A single Joy-Con exposed through Steam is held sideways. Joining
       the other half changes the labels even if Steam keeps the slot. */
    names[0] = left;
    steam_scan();
    assert(buttons(0) == B_CROSS && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_SWITCH);
    assert(input_prompt(14, label, sizeof label) == 12 && !strcmp(label, "<"));
    assert(input_prompt(3, label, sizeof label) == 4 && !strcmp(label, "-"));
    switch_slot(a, SW_LEFT, 0, REST);
    assert(buttons(0) == B_CROSS && !buttons(1));
    int single = input_prompt(-1, 0, 0);
    switch_slot(a + 1, SW_RIGHT, SWB_B, REST);
    assert(buttons(0) == B_CROSS && !buttons(1));
    assert(input_prompt(-1, 0, 0) != single);
    assert(input_prompt(14, label, sizeof label) == 12 && !strcmp(label, "B"));
    /* With a separate Steam slot for each half, use single-pad labels
       even if direct HID sees the two halves as a pair. */
    names[1] = right2;
    connected = virtuals = 3;
    steam_scan();
    assert(buttons(0) == B_CROSS && input_prompt(14, label, sizeof label) == 12 && !strcmp(label, "<"));
    slots[0].pad.buttons = 0;
    slots[1].pad.buttons = 0x1000;
    assert(buttons(0) == B_CROSS && input_prompt(14, label, sizeof label) == 12 && !strcmp(label, "A"));
    slots[1].pad.buttons = 0;
    slots[0].pad.buttons = 0x1000;
    names[1] = NULL;
    connected = virtuals = 1;
    names[0] = right;
    steam_scan();
    assert(buttons(0) == B_CROSS && !buttons(1));
    assert(input_prompt(14, label, sizeof label) == 12 && !strcmp(label, "B"));
    hid_release(a);
    assert(buttons(0) == B_CROSS && !buttons(1));
    assert(input_prompt(14, label, sizeof label) == 12 && !strcmp(label, "A"));
    assert(input_prompt(3, label, sizeof label) == 4 && !strcmp(label, "+"));
    hid_release(a + 1);
    pads[a].kind = pads[a + 1].kind = 0;
    slots[0].pad.buttons = 0;
    steam_launch = connected = virtuals = 0;
    names[0] = NULL;
    steam_scan();
    assert(!buttons(0));
}

static void switch_input_tests(void)
{
    char text[24];
    const int a = SW_FIRST, b = SW_FIRST + 1;
    BYTE sticks[4];
    unsigned int w;
    int i;
    /* nothing else is there */
    connected = virtuals = 0;
    steam_launch = 0;
    steam_mode = STEAM_AUTO;
    names[0] = names[1] = NULL;
    steam_scan();
    for (i = 0; i < SW_FIRST; i++) hid_release(i);
    now += 5000;
    assert(!buttons(0) && pad_who[0] == -1);

    /* a Pro Controller: each game button, and B is cross */
    static const DWORD wire[16] = { SWB_MINUS, SWB_LS, SWB_RS, SWB_PLUS, SWB_UP, SWB_RIGHT, SWB_DOWN, SWB_LEFT, SWB_ZL, SWB_ZR,
                                    SWB_L, SWB_R, SWB_X, SWB_A, SWB_B, SWB_Y };
    for (i = 0; i < 16; i++) {
        switch_slot(a, SW_PRO, wire[i], REST);
        assert(buttons(0) == 1u << i && pad_who[0] == 4 + a);
    }
    assert((input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_SWITCH);
    assert(input_prompt(14, text, sizeof text) == 12 && !strcmp(text, "B"));
    assert(input_prompt(13, text, sizeof text) == 13 && !strcmp(text, "A"));
    assert(input_prompt(3, text, sizeof text) == 4 && !strcmp(text, "+"));
    /* another button for cross, and the prompt with it */
    w = input_prompt(-1, 0, 0);
    input_setting("buttons", "5,6,7,4,0,3,1,2,16,17,8,9,15,12,13,14");
    switch_slot(a, SW_PRO, SWB_A, REST);
    assert(buttons(0) == B_CROSS && (unsigned)input_prompt(-1, 0, 0) != w);
    assert(input_prompt(14, text, sizeof text) == 13 && !strcmp(text, "A"));
    input_bind(3, 0, NULL, 0);
    /* rumble goes to the worker, and only while the window is in front */
    input_rumble(0, 1, 180);
    assert((DWORD)steam_motors[a] == 0xb000b4b4u);
    input_rumble_off();
    assert(!steam_motors[a]);
    /* a second pad: player one's is the one that is used. The other's drift, and a held button, do not take it back */
    switch_slot(a, SW_PRO, 0, REST);
    connected = 1;
    memset(slots, 0, sizeof slots);
    now += 2010;
    slots[0].pad.lx = 3000;
    assert(!buttons(0) && pad_who[0] == 4 + a);
    assert((input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_SWITCH);
    slots[0].pad.buttons = 0x1000;
    assert(buttons(0) == B_CROSS && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_XBOX);
    slots[0].pad.buttons = 0;
    assert(!buttons(0));
    now += 100;
    switch_slot(a, SW_PRO, SWB_B, REST);
    /* A known physical Xbox pad and a Switch pad are distinct. */
    assert(buttons(0) == B_CROSS && pad_who[0] == 4 + a && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_SWITCH);
    switch_slot(a, SW_PRO, 0, REST);
    for (i = 0; i < 20; i++, now += 16) assert(!buttons(0) && pad_who[0] == 4 + a);
    slots[0].pad.buttons = 0x4000;
    assert(buttons(0) == B_SQUARE && pad_who[0] == 0);
    now += 5000;                                         /* now stuck: the other one takes over and keeps it */
    switch_slot(a, SW_PRO, SWB_A, REST);
    assert(buttons(0) == B_SQUARE);
    slots[0].pad.buttons = 0;
    /* the same pad twice, through XInput and directly: XInput's is used, however long the button is held */
    switch_slot(a, SW_PRO, 0, REST);
    assert(!buttons(0));
    now += 100;
    switch_slot(a, SW_PRO, SWB_B, REST);
    slots[0].pad.buttons = 0x1000;
    for (i = 0; i < 20; i++, now += 16) assert(buttons(0) == B_CROSS && pad_who[0] == 0);
    slots[0].pad.buttons = 0;
    switch_slot(a, SW_PRO, 0, REST);
    assert(!buttons(0) && pad_who[0] == 0);
    /* Protect the profile of a Steam device whose identity is still missing. */
    steam_launch = 1;
    virtuals = 1;
    connected = 0; now += 2010; buttons(0);
    connected = 1; now += 2010;
    switch_slot(a, SW_PRO, SWB_B, REST);
    for (i = 0; i < 20; i++, now += 16) assert(!buttons(0) && pad_who[0] == 0);
    names[0] = "\\\\.\\pipe\\HID#VID_045E&PID_028E&IG_00#057e&2009&0123456789abcdef#0#1234";
    steam_scan();
    slots[0].pad.buttons = 0x1000;
    assert(buttons(0) == B_CROSS && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_SWITCH);
    steam_launch = 0;
    virtuals = connected = 0;
    names[0] = NULL;
    steam_scan();
    now += 2010;

    /* out of reach for two seconds, and back */
    switch_slot(a, SW_PRO, 0, REST);
    assert(!buttons(0) && pad_who[0] == 4 + a);
    switch_service(a, now + 2001);
    assert(!buttons(0) && pad_who[0] == -1 && (input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_KEYS);
    switch_slot(a, SW_PRO, SWB_Y, REST);
    assert(buttons(0) == B_SQUARE);
    hid_release(a);
    pads[a].kind = 0;

    /* one left Joy-Con, sideways: its four buttons are the face buttons, SL and SR L1 and R1, the stick turned */
    static const DWORD left[][2] = { { SWB_LEFT, B_CROSS }, { SWB_DOWN, B_CIRCLE }, { SWB_UP, B_SQUARE }, { SWB_RIGHT, B_TRIANGLE },
                                     { SWB_LSL, B_L1 }, { SWB_LSR, B_R1 }, { SWB_L, B_L2 }, { SWB_ZL, B_R2 },
                                     { SWB_MINUS, B_START }, { SWB_CAPTURE, B_SELECT } };
    static const DWORD right[][2] = { { SWB_A, B_CROSS }, { SWB_X, B_CIRCLE }, { SWB_B, B_SQUARE }, { SWB_Y, B_TRIANGLE },
                                      { SWB_RSL, B_L1 }, { SWB_RSR, B_R1 }, { SWB_R, B_L2 }, { SWB_ZR, B_R2 },
                                      { SWB_PLUS, B_START }, { SWB_HOME, B_SELECT } };
    for (i = 0; i < 10; i++) {
        switch_slot(a, SW_LEFT, left[i][0], REST);
        assert(buttons(0) == left[i][1]);
    }
    assert(input_prompt(14, text, sizeof text) == 12 && !strcmp(text, "<"));
    switch_slot(a, SW_LEFT, 0, 3500, 2100, 1800, 2300);      /* towards its right side, which is up now */
    w = 0;
    input_pad(0, &w, sticks);
    assert(!w && sticks[3] == 0 && sticks[2] == 0x80);
    switch_slot(a, SW_LEFT, 0, 2000, 3500, 1800, 2300);      /* its top points left */
    input_pad(0, &w, sticks);
    assert(sticks[2] == 0 && (sticks[3] == 0x80 || sticks[3] == 0x7f));
    switch_slot(a, SW_LEFT, 0, REST);
    /* a right one joins it: one pad, both halves */
    switch_slot(b, SW_RIGHT, SWB_A, REST);
    assert(buttons(0) == B_CIRCLE && !buttons(1) && pad_who[1] == -1 && pads[b].lead == a);
    assert(input_prompt(14, text, sizeof text) == 12 && !strcmp(text, "B"));
    switch_slot(a, SW_LEFT, SWB_LEFT | SWB_ZL, 3500, 2100, 0, 0);
    switch_slot(b, SW_RIGHT, SWB_PLUS, 0, 0, 1800, 3800);
    w = 0;
    input_pad(0, &w, sticks);
    assert(w == (B_LEFT | B_L2 | B_START) && sticks[2] == 0xff && sticks[1] == 0 && sticks[0] == 0x80);
    /* the left one goes: the right one alone, sideways the other way round */
    hid_release(a);
    for (i = 0; i < 10; i++) {
        switch_slot(b, SW_RIGHT, right[i][0], REST);
        assert(buttons(0) == right[i][1]);
    }
    assert(input_prompt(14, text, sizeof text) == 12 && !strcmp(text, "A") && pad_who[0] == 4 + b);
    switch_slot(b, SW_RIGHT, 0, 2000, 2100, 800, 2300);      /* towards its left side, which is up now */
    input_pad(0, &w, sticks);
    assert(sticks[3] == 0);
    /* two pairs are two pads */
    switch_slot(b, SW_RIGHT, 0, REST);
    pads[a].kind = 0;
    switch_slot(a, SW_LEFT, 0, REST);
    switch_slot(SW_FIRST + 2, SW_RIGHT, SWB_X, REST);
    switch_slot(SW_FIRST + 3, SW_LEFT, 0, REST);
    now += 60;
    buttons(0);
    assert(reports[a].live && !reports[b].live && !reports[SW_FIRST + 2].live && reports[SW_FIRST + 3].live);
    /* Losing the first left half must not move its right half into
       the other player's intact pair. The same holds on reconnect. */
    assert(pads[b].lead == a && pads[a + 2].lead == a + 3);
    hid_release(a);
    assert(pads[b].lead == b && reports[b].live && reports[b].form == 2);
    assert(pads[a + 2].lead == a + 3 && reports[a + 3].st.pad.buttons == 0x8000);
    switch_slot(a, SW_LEFT, 0, REST);
    assert(pads[b].lead == a && pads[a + 2].lead == a + 3);
    hid_release(b);
    assert(reports[a].live && reports[a].form == 1 && pads[a + 2].lead == a + 3);
    switch_slot(b, SW_RIGHT, SWB_PLUS, REST);
    assert(pads[b].lead == a && reports[a].st.pad.buttons == 0x10);
    assert(pads[a + 2].lead == a + 3 && reports[a + 3].st.pad.buttons == 0x8000);
    for (i = 0; i < 4; i++) { hid_release(SW_FIRST + i); pads[SW_FIRST + i].kind = 0; }

    /* the names of the setting */
    assert(dw2_prompts_parse("auto") == 0 && dw2_prompts_parse("Switch") == 3 && dw2_prompts_parse("steam ") == 4 &&
           dw2_prompts_parse("original") == 6 && dw2_prompts_parse("steamy") == -1 && dw2_prompts_parse("") == -1);
    input_setting("prompts", "playstation");
    assert((input_prompt(-1, 0, 0) & 255) == DW2_PROMPT_PS);
    input_setting("prompts", "keyboard");
    assert(input_prompt(14, text, sizeof text) == 256 + 'K' && !strcmp(text, "K") && input_prompt(4, text, sizeof text) == 256 + VK_UP &&
           !strcmp(text, "^"));
    char ini[1536];
    assert(input_settings_text(ini, sizeof ini) < (int)sizeof ini && strstr(ini, "prompts=keyboard\r\n"));
    input_setting("prompts", "what");
    assert(input_prompt_style(-1) == 0);
}

int main(int argc, char **argv)
{
    const int slot = PS_MAX;
    hid_pad *p = &pads[slot];
    xi_state s = {0};
    unsigned int more = 0;
    BYTE b[64] = {0};
    if (argc == 2 && !strcmp(argv[1], "--probe")) {
        probe = 1;
        input_init();
        for (int i = 0; i < 120; i++) {
            buttons(0);
            buttons(1);
            Sleep(25);
        }
        return 0;
    }
    USHORT caps[] = {1, 0xff00, 54, 64, 64};
    for (int i = 0x1302; i <= 0x1305; i++) assert(steam_collection(0x28de, i, caps));
    assert(!steam_collection(0x28de, 0x1102, caps));
    assert(!steam_collection(0x054c, 0x1304, caps));
    caps[0] = 2;
    assert(!steam_collection(0x28de, 0x1304, caps));
    caps[0] = 1; caps[1] = 1;
    assert(!steam_collection(0x28de, 0x1304, caps));
    b[0] = 0x42;
    assert(!steam_parse(b, 0, &s, &more) && !steam_parse(b, 45, &s, &more));
    b[0] = 0x43;
    assert(!steam_parse(b, 54, &s, &more) && !s.packet);
    b[0] = 0x45;
    b[7] = 0x7f; b[9] = 0xff; b[11] = 0x80; b[12] = 255; b[13] = 127;
    b[14] = 255; b[15] = 127; b[17] = 0x80;
    assert(steam_parse(b, 46, &s, &more) == 1);
    assert(s.pad.lt == 254 && !s.pad.rt && s.pad.lx == -32768 && s.pad.ly == 32767);
    assert(s.pad.rx == 32767 && s.pad.ry == -32768);
    assert(axis(s.pad.ry, 1) == 255 && axis(s.pad.ly, 1) == 0);
    b[0] = 0x47; b[6] = 0x80; b[7] = 15; b[8] = 0x7f; b[9] = 15;
    assert(steam_parse(b, 54, &s, &more) && pad_word(&s) == (1u << 16));
    /* Wire bit for each DualShock button, in the port's own order. */
    static const int wire[16] = {14,15,5,6,13,11,10,12,27,23,19,9,3,1,0,2};
    for (int i = 0; i < 16; i++) {
        state(slot, 0x42, 1u << wire[i]);
        assert(buttons(0) == (1u << i));
    }
    state(slot, 0x47, (1u << 15) | (1u << 5));
    assert(buttons(0) == (B_L3 | B_R3) && buttons(0) == (B_L3 | B_R3) && shots == 1);
    state(slot, 0x45, (1u << 16) | (1u << 4) | (1u << 25) | (1u << 21));
    assert(!buttons(0));
    input_bind(1, 14, NULL, 0);
    assert(!input_bind(2, 14, NULL, 0));
    state(slot, 0x47, 1u << 17);
    assert(input_bind(2, 14, NULL, 0) && pad_bind[14] == 18 && saved == 1);
    assert(buttons(0) == B_CROSS);
    input_setting("buttons", "18,19,20,21,22,23,24");
    assert(pad_bind[6] == pad_default[6]);
    static const int rear[] = {17, 7, 18, 8, 26, 22};
    for (int i = 0; i < 6; i++) {
        state(slot, 0x42, 1u << rear[i]);
        assert((buttons(0) & 63) == (1u << i));
    }
    input_bind(3, 0, NULL, 0);
    state(slot, 0x42, 1);
    hid_set_feature = mock_feature;
    p->feature = 64;
    steam_service(slot, p->received);
    assert(!features);
    video_focused = 1;
    steam_service(slot, p->received);
    steam_service(slot, p->received + 1);
    assert(features == 1);
    video_focused = 0;
    input_rumble(0, 1, 180);
    assert((DWORD)steam_motors[slot] == 0xb000b4b4u);
    steam_rumble_report(b, sizeof b, steam_motors[slot]);
    assert(b[0] == 0x80 && steam_u16(b + 4) == 0xb4b4 && steam_u16(b + 7) == 0xb000 && !b[63]);
    input_rumble_off();
    assert(!steam_motors[slot]);

    xi_get_state = mock_xi;
    xi_caps = mock_caps;
    xi_set_state = mock_rumble;
    connected = 1;
    slots[0].pad.buttons = 0x2000;
    assert(buttons(0) == B_CROSS && buttons(1) == B_CIRCLE);
    steam_launch = 1;
    assert(buttons(0) == B_CROSS && buttons(1) == B_CIRCLE);
    connected = 0;
    assert(buttons(0) == B_CROSS);
    connected = virtuals = 1;
    now += 2010; /* the poll backoff on a disconnected XInput slot */
    assert(buttons(0) == B_CIRCLE && !buttons(1) && pad_who[1] == -1);

    /* Non-Steam shortcut. Both devices are mapped by Steam Input. An idle
       Xbox pad owns index zero, the Steam Controller sends Start at one.
       The real game only ever reads port zero. */
    connected = virtuals = 3;
    slots[0].pad.buttons = 0;
    slots[0].pad.lx = 1600;
    slots[1].pad.buttons = 0x10;
    now += 2010;
    assert(buttons(0) == B_START && pad_who[0] == 1);
    assert(!buttons(1) && pad_who[1] == 0);
    slots[1].pad.buttons = 0;
    assert(!buttons(0) && pad_who[0] == 1);
    input_rumble(0, 1, 128);
    assert(motors[1].left == 0x8080 && !motors[0].left);
    slots[0].pad.buttons = 0x2000;
    assert(buttons(0) == B_CIRCLE && !motors[1].left && !motors[1].right);
    assert(!buttons(1) && pad_who[1] == 1);
    connected = virtuals = 1;
    assert(buttons(0) == B_CIRCLE && !buttons(1));
    shortcut_tests();
    steam_launch = 0;
    steam_mode = STEAM_DIRECT;
    assert(buttons(0) == B_CROSS && !buttons(1));
    state(slot + 1, 0x45, 4);
    assert(buttons(1) == B_SQUARE);
    p->buf[0] = 0x43;
    hid_receive(slot, 54);
    assert(buttons(0) == B_CROSS);
    p->buf[0] = 0x79; p->buf[1] = 1;
    hid_receive(slot, 54);
    assert(buttons(0) == B_SQUARE && !buttons(1));
    state(slot, 0x42, 8);
    assert(buttons(0) == B_TRIANGLE);
    steam_service(slot, p->received + 1001);
    assert(buttons(0) == B_SQUARE);
    pads[slot + 1].buf[0] = 0x46; pads[slot + 1].buf[1] = 1;
    hid_receive(slot + 1, 54);
    assert(buttons(0) == B_CIRCLE);
    pads[0].kind = 1;
    pads[0].buf[0] = 1; pads[0].buf[5] = 0x88;
    hid_receive(0, 64);
    assert(buttons(1) == B_TRIANGLE);
    switch_report_tests();
    switch_input_tests();
    mixed_controller_tests();
    puts("Passed Steam Controller reports, bindings, non-Steam shortcuts, all four XInput slots, rumble, reconnect and PlayStation coexistence; Switch set-up, calibration, buttons, Joy-Con pairs and single ones, the choice of controller and the prompts' device");
    return 0;
}
