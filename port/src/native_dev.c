/* port/src/native_dev.c: development tools for the move to a native renderer (PC build only;
   docs/pc_port/NATIVE_PLAN.md). Nothing here changes what the game does.

   DW2_MODELDUMP=1: the first time draw_model_vu1 draws a model (by its packet header), the unit's own packet and
   every block the header references are listed to modeldump.txt in the current folder as VIF commands: what is
   uploaded where (UNPACK format, count, VU address), which program starts (MSCAL, MSCNT), and the GIF tags and
   register writes of DIRECT blocks. This is the model file's layout, read off real models, for the native
   model loader (Step 1). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

char *getenv(const char *name);
int open(const char *path, int flags, ...);
int write(int fd, const void *buf, __SIZE_TYPE__ n);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);

static int dump_fd = -2;
static const void *seen[512];
static int nseen;

static void out(const char *s, int n)
{
    if (dump_fd >= 0 && n > 0)
        write(dump_fd, s, (unsigned int)n);
}

static const char *const unpack_name[16] = { "S-32", "S-16", "S-8", "?", "V2-32", "V2-16", "V2-8", "?",
                                              "V3-32", "V3-16", "V3-8", "?", "V4-32", "V4-16", "V4-8", "V4-5" };

/* one block of VIF codes (qwc quadwords); words of data are shown, the first few of each upload */
static void vif_list(const u32 *w, u32 qwc)
{
    char line[200];
    u32 n = qwc * 4, i = 0, cl = 4, wl = 4;
    while (i < n) {
        u32 code = w[i], cmd = (code >> 24) & 0x7f, num = (code >> 16) & 0xff, imm = code & 0xffff, len;
        int k;
        if (cmd >= 0x60) {
            u32 vnvl = cmd & 15, elems = (vnvl >> 2) + 1, bits = 32 >> (vnvl & 3), cnt = num ? num : 256, words;
            if ((vnvl & 3) == 3) bits = 16, elems = 1;          /* V4-5: one 16-bit word a vertex */
            if (wl > cl) cnt = cl * (cnt / wl) + (cnt % wl < cl ? cnt % wl : cl);
            words = (cnt * elems * bits + 31) / 32;
            k = snprintf(line, sizeof line, "  %4u: UNPACK %-5s n %3u to %03x%s%s%s  (%u words)\n", i, unpack_name[vnvl],
                         cnt, imm & 0x3ff, imm & 0x8000 ? " +TOPS" : "", imm & 0x4000 ? " unsigned" : "",
                         cmd & 0x10 ? " masked" : "", words);
            out(line, k);
            for (k = 0; k < 2 && k * 4 < (int)words; k++) {
                int m = snprintf(line, sizeof line, "        %08x %08x %08x %08x\n", w[i + 1 + k * 4],
                                 w[i + 2 + k * 4], w[i + 3 + k * 4], w[i + 4 + k * 4]);
                out(line, m);
            }
            i += 1 + words;
            continue;
        }
        switch (cmd) {
        case 0x00: k = snprintf(line, sizeof line, "  %4u: NOP\n", i); len = 1; break;
        case 0x01: cl = imm & 0xff; wl = imm >> 8; k = snprintf(line, sizeof line, "  %4u: STCYCL cl %u wl %u\n", i, cl, wl); len = 1; break;
        case 0x02: k = snprintf(line, sizeof line, "  %4u: OFFSET %x\n", i, imm & 0x3ff); len = 1; break;
        case 0x03: k = snprintf(line, sizeof line, "  %4u: BASE %x\n", i, imm & 0x3ff); len = 1; break;
        case 0x04: k = snprintf(line, sizeof line, "  %4u: ITOP %x\n", i, imm & 0x3ff); len = 1; break;
        case 0x05: k = snprintf(line, sizeof line, "  %4u: STMOD %u\n", i, imm & 3); len = 1; break;
        case 0x06: k = snprintf(line, sizeof line, "  %4u: MSKPATH3 %u\n", i, (imm >> 15) & 1); len = 1; break;
        case 0x07: k = snprintf(line, sizeof line, "  %4u: MARK %x\n", i, imm); len = 1; break;
        case 0x10: case 0x11: case 0x13: k = snprintf(line, sizeof line, "  %4u: FLUSH%s\n", i, cmd == 0x10 ? "E" : cmd == 0x11 ? "" : "A"); len = 1; break;
        case 0x14: case 0x15: k = snprintf(line, sizeof line, "  %4u: MSCAL%s %04x\n", i, cmd == 0x15 ? "F" : "", imm * 8); len = 1; break;
        case 0x17: k = snprintf(line, sizeof line, "  %4u: MSCNT\n", i); len = 1; break;
        case 0x20: k = snprintf(line, sizeof line, "  %4u: STMASK %08x\n", i, w[i + 1]); len = 2; break;
        case 0x30: k = snprintf(line, sizeof line, "  %4u: STROW %08x %08x %08x %08x\n", i, w[i + 1], w[i + 2], w[i + 3], w[i + 4]); len = 5; break;
        case 0x31: k = snprintf(line, sizeof line, "  %4u: STCOL %08x %08x %08x %08x\n", i, w[i + 1], w[i + 2], w[i + 3], w[i + 4]); len = 5; break;
        case 0x4a: k = snprintf(line, sizeof line, "  %4u: MPG %u pairs at %04x\n", i, num ? num : 256, imm * 8); len = 1 + (num ? num : 256) * 2; break;
        case 0x50: case 0x51: {
            u32 q = imm ? imm : 65536, j;
            len = 1;
            while (i + len < n && (i + len) % 4) len++;           /* the data starts on a quadword */
            k = snprintf(line, sizeof line, "  %4u: DIRECT%s %u qw\n", i, cmd == 0x51 ? "HL" : "", q);
            out(line, k);
            for (j = 0; j < q && j < 6; j++) {
                const u32 *d = w + i + len + j * 4;
                int m = snprintf(line, sizeof line, "        %08x%08x %08x%08x\n", d[1], d[0], d[3], d[2]);
                out(line, m);
            }
            i += len + q * 4;
            continue;
        }
        default: k = snprintf(line, sizeof line, "  %4u: ? %08x\n", i, code); len = 1; break;
        }
        out(line, k);
        i += len;
    }
}

typedef struct { u32 first, qwc; const u32 *data; u32 last; } dev_ref;
typedef struct { u32 tag[2]; u32 reserved, ref_count; const dev_ref *refs; } dev_header;

/* draw_model_vu1 (PC guard): `header` is the model's packet header, `unit` the unit's own packet of `unit_qwc` */
void dw2_dev_model(const void *header, const void *unit, int unit_qwc)
{
    const dev_header *h = (const dev_header *)header;
    char line[160];
    u32 r;
    int k;
    if (dump_fd == -2) {
        dump_fd = getenv("DW2_MODELDUMP") ? open("modeldump.txt", 0x241, 0644) : -1;
    }
    if (dump_fd < 0 || nseen >= 512)
        return;
    for (k = 0; k < nseen; k++)
        if (seen[k] == header)
            return;
    seen[nseen++] = header;
    k = snprintf(line, sizeof line, "model %08x: tag %08x%08x, %u references; the unit's packet %d qw\n",
                 (u32)(__UINTPTR_TYPE__)header, h->tag[1], h->tag[0], h->ref_count, unit_qwc);
    out(line, k);
    {
        const u32 *u = (const u32 *)unit;
        int q;
        for (q = 0; q < 14 && q < unit_qwc; q++) {
            k = snprintf(line, sizeof line, "  unit qw %2d: %08x %08x %08x %08x\n", q, u[q * 4], u[q * 4 + 1],
                         u[q * 4 + 2], u[q * 4 + 3]);
            out(line, k);
        }
    }
    for (r = 0; r < h->ref_count && r < 64; r++) {
        k = snprintf(line, sizeof line, " reference %u: %u qw at %08x\n", r, h->refs[r].qwc, (u32)(__UINTPTR_TYPE__)h->refs[r].data);
        out(line, k);
        vif_list(h->refs[r].data, h->refs[r].qwc);
    }
}

/* draw_weapon (PC guard, development): a weapon's blocks, once each, to modeldump.txt (DW2_MODELDUMP) */
void dw2_dev_weapon(const void *weapon)
{
    const struct { u32 tex[2]; u32 unused, count; const dev_ref *refs; } *w = weapon;
    char line[120];
    u32 r;
    int k;
    if (dump_fd == -2)
        dump_fd = getenv("DW2_MODELDUMP") ? open("modeldump.txt", 0x241, 0644) : -1;
    if (dump_fd < 0 || !w || nseen >= 512)
        return;
    for (k = 0; k < nseen; k++)
        if (seen[k] == weapon)
            return;
    seen[nseen++] = weapon;
    k = snprintf(line, sizeof line, "weapon %08x: %u references\n", (u32)(__UINTPTR_TYPE__)weapon, w->count);
    out(line, k);
    for (r = 0; r < w->count && r < 16; r++) {
        k = snprintf(line, sizeof line, " reference %u: %u qw at %08x\n", r, w->refs[r].qwc, (u32)(__UINTPTR_TYPE__)w->refs[r].data);
        out(line, k);
        vif_list(w->refs[r].data, w->refs[r].qwc);
    }
}
