/* Nintendo Switch controllers: the Pro Controller and the Joy-Cons.
   Wire format references:
     https://github.com/dekuNukem/Nintendo_Switch_Reverse_Engineering
     https://github.com/libsdl-org/SDL/blob/main/src/joystick/hidapi/SDL_hidapi_switch.c
   Nothing here touches a device: input.c reads and writes the reports, port/tests/windows_input.c makes them up.

   A report becomes XInput's form with the face buttons by their place, not by their letter: the bottom one (B) is
   A there and so cross, the right one (A) circle, the left one (Y) square and the top one (X) triangle. + is Start,
   - Back, L and R the shoulders, ZL and ZR the triggers (they only click).

   Two Joy-Cons, a left and a right one, are one pad. One alone is held sideways, its rail (SL, SR) up: its four
   buttons are the face buttons by their place there, SL and SR the shoulders, its L or R the left trigger, ZL or ZR
   the right one, its + or - Start and Home or Capture Back. The game takes the left stick for the directional
   buttons too, so it can be played that way.

   Set-up. By USB a pad first wants a handshake (80 02), 3 Mbit (80 03), the handshake again and "talk by USB only"
   (80 04). Then, by USB and Bluetooth alike, commands inside report 01 are answered in report 21: the sticks' factory
   calibration (flash 603d) and the player's own (8010) are read, the full reports (30, 60 or 120 a second) asked for,
   vibration switched on and the first player light lit. Until then a pad on Bluetooth sends the short report 3f,
   which is read as well. */
#ifndef DW2_SWITCH_PAD_H
#define DW2_SWITCH_PAD_H

enum { SW_PRO = 1, SW_LEFT = 2, SW_RIGHT = 3 };

/* a pad of these products, or 0. The charging grip shows each of its Joy-Cons as an interface of its own; which one it
   is comes with the first answer (sw_reply) */
static int switch_product(unsigned vendor, unsigned product)
{
    if (vendor != 0x057e) return 0;
    return product == 0x2009 || product == 0x200e ? SW_PRO : product == 0x2006 ? SW_LEFT : product == 0x2007 ? SW_RIGHT : 0;
}

/* a stick's calibration: per axis the centre, and how far it goes below and above it */
typedef struct { int mid[2], below[2], above[2]; } sw_cal;

/* the steps of the set-up, in order; SW_READY: everything was asked for */
enum { SW_USB_HELLO, SW_USB_SPEED, SW_USB_HELLO2, SW_USB_ONLY, SW_INFO, SW_FACTORY, SW_USER, SW_VIBRATE, SW_LIGHT, SW_FULL,
       SW_READY };

typedef struct {
    int type, usb, step, tries, again;     /* again: set-ups begun since the last full report */
    int had;                              /* full reports have come */
    unsigned char count;                  /* the running number of the reports sent */
    DWORD sent, full;                     /* when the step's command went out; when the last full report came */
    sw_cal stick[2];                      /* left, right */
    unsigned int raw;                     /* the last report's buttons (SWB_*) */
    int x[2], y[2];                       /* ... and its sticks, calibrated, as XInput has them (up is positive) */
} sw_pad;

/* the buttons of the full report: its right, shared and left bytes */
enum { SWB_Y = 0x1, SWB_X = 0x2, SWB_B = 0x4, SWB_A = 0x8, SWB_RSR = 0x10, SWB_RSL = 0x20, SWB_R = 0x40, SWB_ZR = 0x80,
       SWB_MINUS = 0x100, SWB_PLUS = 0x200, SWB_RS = 0x400, SWB_LS = 0x800, SWB_HOME = 0x1000, SWB_CAPTURE = 0x2000,
       SWB_DOWN = 0x10000, SWB_UP = 0x20000, SWB_RIGHT = 0x40000, SWB_LEFT = 0x80000, SWB_LSR = 0x100000,
       SWB_LSL = 0x200000, SWB_L = 0x400000, SWB_ZL = 0x800000 };

static void sw_cal_default(sw_cal *c)
{
    int i;
    for (i = 0; i < 2; i++) { c->mid[i] = 2048; c->below[i] = c->above[i] = 1400; }
}

static void sw_start(sw_pad *s, int type, int usb)
{
    memset(s, 0, sizeof *s);
    s->type = type;
    s->usb = usb;
    s->step = usb ? SW_USB_HELLO : SW_INFO;
    sw_cal_default(&s->stick[0]);
    sw_cal_default(&s->stick[1]);
}

static int sw_12(const BYTE *p, int k)     /* the k-th of the 12-bit numbers packed two to three bytes */
{
    p += k / 2 * 3;
    return k & 1 ? p[1] >> 4 | p[2] << 4 : p[0] | (p[1] & 15) << 8;
}

/* nine bytes of calibration: the left stick's are above, centre, below, the right one's centre, below, above. Erased
   or damaged memory changes nothing. */
static void sw_cal_read(sw_cal *c, const BYTE *p, int right)
{
    int mid = right ? 0 : 2, below = right ? 2 : 4, above = right ? 4 : 0, i;
    for (i = 0; i < 2; i++) {
        int m = sw_12(p, mid + i), b = sw_12(p, below + i), a = sw_12(p, above + i);
        if (m < 0x200 || m > 0xe00 || b < 0x100 || b > 0xc00 || a < 0x100 || a > 0xc00) return;
    }
    for (i = 0; i < 2; i++) {
        c->mid[i] = sw_12(p, mid + i);
        c->below[i] = sw_12(p, below + i);
        c->above[i] = sw_12(p, above + i);
    }
}

static int sw_axis(const sw_cal *c, int axis, int v)
{
    int d = v - c->mid[axis], range = d < 0 ? c->below[axis] : c->above[axis];
    d = d * 32767 / range;
    return d < -32767 ? -32767 : d > 32767 ? 32767 : d;
}

/* A calibration reply includes a four-byte address, a byte count and
   that many bytes starting at offset 20. Ignore the unused tail of the
   HID buffer, which can belong to an earlier, longer report. */
static int sw_cal_reply(const BYTE *r, DWORD len, unsigned address, unsigned bytes)
{
    return len >= 20 + bytes && r[14] == 0x10 && r[15] == (address & 255) && r[16] == address >> 8 &&
           !r[17] && !r[18] && r[19] == bytes;
}

/* The answer to a command (report 21), or to a USB handshake (81): 1 when it is the one the step waits for */
static int sw_reply(sw_pad *s, const BYTE *r, DWORD len)
{
    if (r[0] == 0x81)
        return len >= 2 && ((r[1] == 2 && (s->step == SW_USB_HELLO || s->step == SW_USB_HELLO2)) ||
                            (r[1] == 3 && s->step == SW_USB_SPEED));
    if (r[0] != 0x21 || len < 15 || !(r[13] & 0x80)) return 0;
    const BYTE *d = r + 15;
    switch (s->step) {
    case SW_INFO:
        if (len < 18 || r[14] != 0x02) return 0;
        if (d[2] >= 1 && d[2] <= 3) s->type = d[2] == 1 ? SW_LEFT : d[2] == 2 ? SW_RIGHT : SW_PRO;
        return 1;
    case SW_FACTORY:
        if (!sw_cal_reply(r, len, 0x603d, 18)) return 0;
        sw_cal_read(&s->stick[0], d + 5, 0);
        sw_cal_read(&s->stick[1], d + 14, 1);
        return 1;
    case SW_USER:
        if (!sw_cal_reply(r, len, 0x8010, 22)) return 0;
        if (d[5] == 0xb2 && d[6] == 0xa1) sw_cal_read(&s->stick[0], d + 7, 0);
        if (d[16] == 0xb2 && d[17] == 0xa1) sw_cal_read(&s->stick[1], d + 18, 1);
        return 1;
    case SW_VIBRATE: return r[14] == 0x48;
    case SW_LIGHT: return r[14] == 0x30;
    case SW_FULL: return r[14] == 0x03;
    }
    return 0;
}

/* Vibration, for one side: the two motors' strengths (0 to 255) at the frequencies SDL uses. The wire's scale is
   logarithmic; the table is its value for sixteen strengths up to three quarters, enough for a pad in the hand. */
static void sw_rumble_side(BYTE *o, int light, int heavy)
{
    static const BYTE step[17] = { 0, 10, 17, 23, 30, 36, 45, 52, 58, 64, 69, 73, 77, 81, 84, 87, 90 };
    int hi = step[(light + 15) / 16], lo = step[(heavy + 15) / 16];
    o[0] = 0x00; o[1] = 0x01; o[2] = 0x40; o[3] = 0x40;            /* still */
    if (!hi && !lo) return;
    o[0] = 0x74;
    o[1] = (BYTE)(hi * 2);
    o[2] = (BYTE)(0x3d | (lo & 1 ? 0x80 : 0));
    o[3] = (BYTE)(0x40 + lo / 2);
}

/* motors: the light one in the high 16 bits, the heavy one in the low 16 (as the Steam Controller's) */
static void sw_rumble(BYTE *o, DWORD motors)
{
    int light = (int)(motors >> 24), heavy = (int)(motors >> 8 & 255);
    sw_rumble_side(o, light, heavy);
    sw_rumble_side(o + 4, light, heavy);
}

/* the report that keeps the motors as they are to be: 10 */
static DWORD sw_rumble_report(sw_pad *s, BYTE *o, DWORD size, DWORD motors)
{
    memset(o, 0, size);
    o[0] = 0x10;
    o[1] = s->count++ & 15;
    sw_rumble(o + 2, motors);
    return size;
}

/* the report that asks for the step's answer; 0 when there is nothing to ask */
static DWORD sw_ask(sw_pad *s, BYTE *o, DWORD size)
{
    static const BYTE command[SW_READY][8] = {      /* bytes that follow, then they */
        [SW_USB_HELLO] = { 1, 0x02 }, [SW_USB_SPEED] = { 1, 0x03 }, [SW_USB_HELLO2] = { 1, 0x02 },
        [SW_USB_ONLY] = { 1, 0x04 },
        [SW_INFO] = { 1, 0x02 },
        [SW_FACTORY] = { 6, 0x10, 0x3d, 0x60, 0, 0, 18 },
        [SW_USER] = { 6, 0x10, 0x10, 0x80, 0, 0, 22 },
        [SW_VIBRATE] = { 2, 0x48, 1 }, [SW_LIGHT] = { 2, 0x30, 1 }, [SW_FULL] = { 2, 0x03, 0x30 },
    };
    const BYTE *c;
    if (s->step >= SW_READY || size < 49) return 0;
    c = command[s->step];
    memset(o, 0, size);
    if (s->step <= SW_USB_ONLY) {
        o[0] = 0x80;
        o[1] = c[1];
        return size;
    }
    o[0] = 0x01;
    o[1] = s->count++ & 15;
    sw_rumble(o + 2, 0);
    memcpy(o + 10, c + 1, c[0]);
    return size;
}

/* What to send now, or 0. A step not answered in time is asked again, and after four tries left out: a copy of a pad
   may not know every command, and its sticks then keep the ordinary calibration. Full reports that stop coming (the
   pad was reset, or another program changed its mode) start the set-up again; a pad that never sends one, only the
   short report, is asked a few times and then left at that. */
static DWORD sw_service(sw_pad *s, DWORD now, BYTE *o, DWORD size)
{
    if (s->step == SW_READY) {
        if (now - s->full < 3000 || s->again >= 3) return 0;
        s->again++;
        s->step = s->usb ? SW_USB_HELLO : SW_INFO;
        s->tries = 0;
        s->sent = 0;
        s->full = now;
    }
    if (s->sent && now - s->sent < (s->step == SW_USB_ONLY ? 20u : 100u)) return 0;
    if (s->sent && (s->step == SW_USB_ONLY || ++s->tries >= 4)) {
        s->step++;
        s->tries = 0;
        if (s->step == SW_READY) {
            s->full = now;
            return 0;
        }
    }
    s->sent = now ? now : 1;
    return sw_ask(s, o, size);
}

/* One report. 1: buttons and sticks are new; 2: an answer the set-up waited for (the next step can go out at once),
   with new buttons too when it is a report 21; 0: nothing */
static int sw_receive(sw_pad *s, const BYTE *r, DWORD len, DWORD now)
{
    int answered = 0, i;
    if (len < 2) return 0;
    if (r[0] == 0x81 || r[0] == 0x21) {
        answered = sw_reply(s, r, len);
        if (!answered) return 0;
        s->step++;
        s->tries = 0;
        s->sent = 0;
        s->full = now;
    }
    if ((r[0] == 0x30 || r[0] == 0x31 || r[0] == 0x21) && len >= 13) {
        if (r[0] != 0x21) { s->full = now; s->again = 0; s->had = 1; }
        s->raw = r[3] | (unsigned)r[4] << 8 | (unsigned)r[5] << 16;
        for (i = 0; i < 2; i++) {
            s->x[i] = sw_axis(&s->stick[i], 0, sw_12(r + 6 + 3 * i, 0));
            s->y[i] = sw_axis(&s->stick[i], 1, sw_12(r + 6 + 3 * i, 1));
        }
        return answered ? 2 : 1;
    }
    if (r[0] == 0x3f && len >= 12 && s->type == SW_PRO) {     /* the short report: by place too, sticks of 16 bits */
        static const unsigned int hat[9] = { SWB_UP, SWB_UP | SWB_RIGHT, SWB_RIGHT, SWB_DOWN | SWB_RIGHT, SWB_DOWN,
                                             SWB_DOWN | SWB_LEFT, SWB_LEFT, SWB_UP | SWB_LEFT, 0 };
        static const unsigned int bit[16] = { SWB_B, SWB_A, SWB_Y, SWB_X, SWB_L, SWB_R, SWB_ZL, SWB_ZR,
                                              SWB_MINUS, SWB_PLUS, SWB_LS, SWB_RS, SWB_HOME, SWB_CAPTURE, 0, 0 };
        unsigned int b = r[1] | (unsigned)r[2] << 8;
        s->raw = hat[r[3] > 8 ? 8 : r[3]];
        for (i = 0; i < 16; i++)
            if (b >> i & 1) s->raw |= bit[i];
        for (i = 0; i < 2; i++) {
            s->x[i] = (r[4 + 4 * i] | r[5 + 4 * i] << 8) - 32768;
            s->y[i] = 32767 - (r[6 + 4 * i] | r[7 + 4 * i] << 8);
        }
        return 1;
    }
    return answered ? 2 : 0;
}

/* a pad's state in XInput's form: a Pro Controller (a), a pair (left a, right b) or one Joy-Con alone (a, b 0) */
static void sw_state(const sw_pad *a, const sw_pad *b, xi_state *out)
{
    typedef struct { unsigned int raw; WORD xi; } button;
    static const button
        whole[] = { { SWB_B, 0x1000 }, { SWB_A, 0x2000 }, { SWB_Y, 0x4000 }, { SWB_X, 0x8000 }, { SWB_L, 0x100 },
                    { SWB_R, 0x200 }, { SWB_PLUS, 0x10 }, { SWB_MINUS, 0x20 }, { SWB_LS, 0x40 }, { SWB_RS, 0x80 },
                    { SWB_UP, 1 }, { SWB_DOWN, 2 }, { SWB_LEFT, 4 }, { SWB_RIGHT, 8 }, { 0, 0 } },
        left[] = { { SWB_LEFT, 0x1000 }, { SWB_DOWN, 0x2000 }, { SWB_UP, 0x4000 }, { SWB_RIGHT, 0x8000 },
                   { SWB_LSL, 0x100 }, { SWB_LSR, 0x200 }, { SWB_MINUS, 0x10 }, { SWB_CAPTURE, 0x20 }, { SWB_LS, 0x40 },
                   { 0, 0 } },
        right[] = { { SWB_A, 0x1000 }, { SWB_X, 0x2000 }, { SWB_B, 0x4000 }, { SWB_Y, 0x8000 }, { SWB_RSL, 0x100 },
                    { SWB_RSR, 0x200 }, { SWB_PLUS, 0x10 }, { SWB_HOME, 0x20 }, { SWB_RS, 0x40 }, { 0, 0 } };
    const button *map = whole;
    unsigned int raw = a->raw, lt = SWB_ZL, rt = SWB_ZR;
    int i;
    xi_gamepad g = {0};
    if (b) {
        raw = (a->raw & 0xff2900) | (b->raw & 0x16ff);         /* each side's own bytes */
        g.lx = (SHORT)a->x[0]; g.ly = (SHORT)a->y[0];
        g.rx = (SHORT)b->x[1]; g.ry = (SHORT)b->y[1];
    } else if (a->type == SW_LEFT) {                            /* turned a quarter to the left */
        map = left; lt = SWB_L; rt = SWB_ZL;
        g.lx = (SHORT)-a->y[0]; g.ly = (SHORT)a->x[0];
    } else if (a->type == SW_RIGHT) {                           /* and to the right */
        map = right; lt = SWB_R; rt = SWB_ZR;
        g.lx = (SHORT)a->y[1]; g.ly = (SHORT)-a->x[1];
    } else {
        g.lx = (SHORT)a->x[0]; g.ly = (SHORT)a->y[0];
        g.rx = (SHORT)a->x[1]; g.ry = (SHORT)a->y[1];
    }
    for (i = 0; map[i].raw; i++)
        if (raw & map[i].raw) g.buttons |= map[i].xi;
    g.lt = raw & lt ? 255 : 0;
    g.rt = raw & rt ? 255 : 0;
    out->pad = g;
    out->packet++;
}
#endif
