/* Valve's dual-stick Steam Controller (Triton). Wire format reference:
   https://github.com/libsdl-org/SDL/tree/main/src/joystick/hidapi/steam
   Keep these reports independent of XInput's ABI and the game's pad layout. */
#ifndef DW2_STEAM_PAD_H
#define DW2_STEAM_PAD_H

static int steam_triton(unsigned vendor, unsigned product)
{
    return vendor == 0x28de && product >= 0x1302 && product <= 0x1305;
}

static int steam_collection(USHORT vendor, USHORT product, const USHORT *caps)
{
    /* Each Puck has four controller collections. Its management interface
       has usage 2 on the same page. Never open that one as a controller. */
    return steam_triton(vendor, product) &&
           caps[1] == 0xff00 && caps[0] == 1 && caps[2] >= 46;
}

/* Steam Input exposes the original VID/PID and XInput index in a virtual
   gamepad's Raw Input name. Only parse the identifying fields. No device
   is opened by name, and neither the name nor its handle is logged.
   https://partner.steamgames.com/doc/features/steam_controller/steam_input_gamepad_emulation_bestpractices */
typedef struct {
    unsigned mapped, triton;
    USHORT vendor[4], product[4];    /* controller behind each virtual XInput device */
} steam_slots;

static void steam_identify(steam_slots *slots, const char *name)
{
    /* ...&IG_00#vvvv&pppp&hhhhhhhhhhhhhhhh#i#process */
    const char *p = strchr(name, '#');
    if (!p || !(p = strchr(p + 1, '#'))) return;
    p++;
    if (strlen(p) < 29 || p[4] != '&' || p[9] != '&' || p[26] != '#' ||
        p[27] < '0' || p[27] > '3' || p[28] != '#') return;
    const char *hex = "0123456789abcdefABCDEF";
    if (strspn(p, hex) != 4 || strspn(p + 5, hex) != 4 || strspn(p + 10, hex) != 16) return;
    unsigned slot = p[27] - '0', bit = 1u << slot;
    unsigned vid = strtoul(p, NULL, 16), pid = strtoul(p + 5, NULL, 16);
    if (!vid || !pid) return;
    slots->mapped |= bit;
    slots->vendor[slot] = (USHORT)vid;
    slots->product[slot] = (USHORT)pid;
    if (steam_triton(vid, pid)) slots->triton |= bit;
    else slots->triton &= ~bit;
}

static unsigned int steam_u16(const BYTE *p)
{
    return p[0] | (unsigned int)p[1] << 8;
}

static BYTE steam_trigger(const BYTE *p)
{
    int value = (SHORT)steam_u16(p);
    return (BYTE)(value > 0 ? value >> 7 : 0);
}

/* Return 1 for new input, -1 for disconnection and 0 for all other
   reports. The timestamped variant only changes fields past the sticks.
   Windows pads the reports to the collection's maximum length. */
static int steam_parse(const BYTE *r, unsigned int len, xi_state *s, unsigned int *extra)
{
    unsigned int bits;
    WORD buttons;
    if (len < 2) return 0;
    if (r[0] == 0x46 || r[0] == 0x79)
        return r[1] == 1 ? -1 : 0;
    if (len < 46 || (r[0] != 0x42 && r[0] != 0x45 && r[0] != 0x47)) return 0;
    bits = steam_u16(r + 2) | (steam_u16(r + 4) << 16);
    buttons = (WORD)((bits & 15) << 12);          /* A B X Y */
    if (bits & (1u << 13)) buttons |= 0x0001;   /* up */
    if (bits & (1u << 10)) buttons |= 0x0002;   /* down */
    if (bits & (1u << 12)) buttons |= 0x0004;   /* left */
    if (bits & (1u << 11)) buttons |= 0x0008;   /* right */
    if (bits & (1u <<  6)) buttons |= 0x0010;   /* start */
    if (bits & (1u << 14)) buttons |= 0x0020;   /* back */
    if (bits & (1u << 15)) buttons |= 0x0040;   /* L3 */
    if (bits & (1u <<  5)) buttons |= 0x0080;   /* R3 */
    if (bits & (1u << 19)) buttons |= 0x0100;   /* LB */
    if (bits & (1u <<  9)) buttons |= 0x0200;   /* RB */
    s->pad.buttons = buttons;
    s->pad.lt = (bits & (1u << 27)) ? 255 : steam_trigger(r + 6);
    s->pad.rt = (bits & (1u << 23)) ? 255 : steam_trigger(r + 8);
    s->pad.lx = (SHORT)steam_u16(r + 10);
    s->pad.ly = (SHORT)steam_u16(r + 12);
    s->pad.rx = (SHORT)steam_u16(r + 14);
    s->pad.ry = (SHORT)steam_u16(r + 16);
    s->packet++;
    /* Explicitly bindable, leaving touch, Steam and quick access alone. */
    *extra = ((bits & (1u << 17)) ? 1u << 18 : 0) |  /* L4 */
             ((bits & (1u <<  7)) ? 1u << 19 : 0) |  /* R4 */
             ((bits & (1u << 18)) ? 1u << 20 : 0) |  /* L5 */
             ((bits & (1u <<  8)) ? 1u << 21 : 0) |  /* R5 */
             ((bits & (1u << 26)) ? 1u << 22 : 0) |  /* left pad click */
             ((bits & (1u << 22)) ? 1u << 23 : 0);   /* right pad click */
    return 1;
}

static void steam_rumble_report(BYTE *out, DWORD size, DWORD motors)
{
    memset(out, 0, size);
    out[0] = 0x80;
    out[4] = (BYTE)motors;
    out[5] = (BYTE)(motors >> 8);
    out[7] = (BYTE)(motors >> 16);
    out[8] = (BYTE)(motors >> 24);
}
#endif
