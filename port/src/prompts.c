/* prompts.c: the button prompts of the device in use (port/include/dw2_prompts_draw.h; PC build only).

   The host says which device player one used last and what its buttons are called (dw2_host_api.prompt, dw2_prompts.h).
   A text the game is about to draw is searched for the signs of the PS2 pad's buttons, for L1 to R3, and for START
   where it is a button; each is drawn as the symbol of the control the player has on that button: a coloured letter, a
   disc, a key with its name. The symbols are drawn here, from lines and distances, at the picture's resolution; there
   is no image file, and none is the makers' artwork.

   What the game computes stays as it is: only the sprites' places change, on their way to the renderer. With the
   game's own prompts (DW2_PROMPT_GAME) nothing here draws. A run that a pad script drives (DW2_PAD) has no device, so
   it shows the game's own unless DW2_PROMPTS names a kind (dw2_prompts.h), or a list of kinds with the same timing as DW2_PAD,
   such as DW2_PROMPTS="playstation,xbox@900,keyboard@1200". */
#include "region.h"
#include "dw2_render.h"
#include "dw2_draw2d.h"
#include "dw2_host.h"
#include "dw2_prompts.h"
#include "dw2_prompts_draw.h"

typedef unsigned int u32;
typedef unsigned long long u64;
extern char *getenv(const char *);
extern unsigned int dw2_vblanks(void);
extern unsigned int dw2_script_clock(void);

unsigned short dw2_prompts_cell[2048];
unsigned char dw2_prompts_centred[256];
unsigned char dw2_prompts_beside[256];

/* the pad's buttons by bit */
enum { B_SELECT, B_L3, B_R3, B_START, B_UP, B_RIGHT, B_DOWN, B_LEFT, B_L2, B_R2, B_L1, B_R1, B_TRIANGLE, B_CIRCLE, B_CROSS,
       B_SQUARE };

static int region(void)
{
#ifdef DW2_UNIFIED
    extern int dw2_image_region;
    return dw2_image_region >= 0 && dw2_image_region < 5 ? dw2_image_region : DW2_REGION_US;
#else
    return DW2_REGION;
#endif
}

/* ---------------------------------------------------------------- the device and its names */

static struct { int kind, serial; int code[16]; char label[16][24]; } now = { 0, -1, {0}, {{0}} };
/* the control each button is on when nothing is bound anew (port/host_windows/input.c) */
static const unsigned char pad_default[16] = { 5, 6, 7, 4, 0, 3, 1, 2, 16, 17, 8, 9, 15, 13, 12, 14 };

static void copy(char *to, const char *from, int size)
{
    int i = 0;
    for (; from[i] && i < size - 1; i++) to[i] = from[i];
    to[i] = 0;
}

/* Use the pad script's clock so loading time cannot advance the labels
   independently of the button presses during a lockstep replay. */
static int scripted(void)
{
    static const char *script;
    static int read;
    const char *p;
    u32 tick;
    int kind = -1;
    if (!read) { script = getenv("DW2_PROMPTS"); read = 1; }
    if (!script || !*script) return -1;
    tick = dw2_script_clock();
    for (p = script; *p; ) {
        int style = dw2_prompts_parse(p);
        u32 from = 0;
        while (*p && *p != ',' && *p != '@') p++;
        if (*p == '@') for (p++; *p >= '0' && *p <= '9'; p++) from = from * 10 + (u32)(*p - '0');
        while (*p && *p != ',') p++;
        if (*p) p++;
        if (tick >= from && style >= 0) kind = style;
    }
    return kind < 0 || kind >= DW2_PROMPT_KINDS ? 0 : kind;
}

int dw2_prompts_on(void)
{
    static const char *const keys[16] = { "BACKSPACE", "Z", "C", "ENTER", "^", ">", "v", "<", "1", "3", "Q", "E", "I", "L",
                                          "K", "J" };
    static u32 at = ~0u;
    int i, kind;
    if (at == dw2_vblanks()) return now.kind;
    at = dw2_vblanks();
    kind = scripted();
    if (kind >= 0) {
        if (now.serial != -2 - kind) {
            now.serial = -2 - kind;
            now.kind = kind;
            for (i = 0; i < 16; i++) {
                now.code[i] = kind == DW2_PROMPT_KEYS ? 256 + i : pad_default[i];
                copy(now.label[i], kind == DW2_PROMPT_KEYS ? keys[i] : dw2_pad_label(kind, 0, pad_default[i]), sizeof now.label[i]);
            }
        }
        return now.kind;
    }
    if (!dw2_host || dw2_host->version < 20 || !dw2_host->prompt || getenv("DW2_PAD"))
        return now.kind = 0;
    i = dw2_host->prompt(-1, 0, 0);
    if (i != now.serial) {
        now.serial = i;
        now.kind = i & 0xff;
        for (i = 0; i < 16; i++) {
            now.label[i][0] = 0;
            now.code[i] = dw2_host->prompt(i, now.label[i], sizeof now.label[i]);
        }
    }
    return now.kind;
}


static int shown(int button)            /* a control is bound to it */
{
    return now.code[button] >= 0 && now.label[button][0];
}

/* ---------------------------------------------------------------- the symbols

   A symbol is 1 high and `wide` wide. It is painted in layers, each a shape given by its distance (negative inside). */

static float root(float v) { return __builtin_sqrtf(v); }
static float larger(float a, float b) { return a > b ? a : b; }
static float smaller(float a, float b) { return a < b ? a : b; }
static float size_of(float v) { return v < 0 ? -v : v; }

/* The letters as strokes on a grid of 4 by 6: pairs of digits, across and down; a space lifts the pen. */
static const char *strokes(char c)
{
    static const char *const letters[26] = {
        "062046 1434", "003041423303 3344453606 0006", "4130100105163645", "00304145360600", "40000646 0333", "400006 0333",
        "41301001051636454323", "0006 4046 0343", "2026", "404536160504", "0006 4004 1346", "000646", "0600234046", "06004640",
        "103041453616050110", "06003041423303", "103041453616050110 2446", "06003041423303 2346", "413010010213334445361605",
        "0040 2026", "000516364540", "002640", "0016233640", "0046 4006", "002340 2326", "00400646" };
    static const char *const digits[10] = {
        "103041453616050110", "112026", "01103041420646", "0110304142334445361605 1333", "36300444", "400002324345361605",
        "4130100105163645443303", "004016", "103041423313020110 1304051636454433", "0516364541301001021343" };
    if (c >= 'A' && c <= 'Z') return letters[c - 'A'];
    if (c >= '0' && c <= '9') return digits[c - '0'];
    switch (c) {
    case '+': return "2125 0343";
    case '-': return "0343";
    case '^': return "2026 022042";
    case 'v': return "2026 042644";
    case '<': return "0343 210325";
    case '>': return "0343 214325";
    case 'x': return "0046 4006";               /* (PlayStation's cross, in a square) */
    case 't': return "20460620";                /* its triangle */
    case 's': return "0040460600";              /* its square */
    case 'm': return "0141 0343 0545";          /* the Menu button */
    case 'w': return "0030340400 3242461614";   /* the View button: a window before another */
    }
    return "";
}

typedef struct paint { u32 *px; int w, h; float unit; } paint;

/* a layer at pixel (i, j): colour 0xBBGGRR where the distance d (in heights) is inside */
static void put(paint *p, int i, int j, float d, u32 rgb)
{
    float a = 0.5f - d * p->unit, was, all;
    u32 *px = &p->px[j * p->w + i], out = 0;
    int k;
    if (a <= 0) return;
    if (a > 1) a = 1;
    was = (float)(*px >> 24) / 128.0f;
    all = a + was * (1 - a);
    for (k = 0; k < 24; k += 8) {
        float n = (float)(rgb >> k & 255), o = (float)(*px >> k & 255);
        out |= (u32)((n * a + o * was * (1 - a)) / all + 0.5f) << k;
    }
    *px = out | (u32)(all * 128.0f + 0.5f) << 24;
}

/* distance to a box of half-size (hx, hy) round (cx, cy) with corners of radius r */
static float box(float x, float y, float cx, float cy, float hx, float hy, float r)
{
    float dx = size_of(x - cx) - hx + r, dy = size_of(y - cy) - hy + r;
    float ax = larger(dx, 0), ay = larger(dy, 0);
    return root(ax * ax + ay * ay) + smaller(larger(dx, dy), 0) - r;
}

/* distance to a letter's middle lines, the letter w by h from (x0, y0) */
static float letter(const char *s, float x, float y, float x0, float y0, float w, float h)
{
    float best = 1e9f, px = 0, py = 0;
    int have = 0;
    for (; *s; s++) {
        float qx, qy;
        if (*s == ' ') { have = 0; continue; }
        qx = x0 + (float)(s[0] - '0') * w / 4;
        qy = y0 + (float)(s[1] - '0') * h / 6;
        s++;
        if (have) {
            float ex = qx - px, ey = qy - py, fx = x - px, fy = y - py, n = ex * ex + ey * ey;
            float t = n > 0 ? (fx * ex + fy * ey) / n : 0;
            t = t < 0 ? 0 : t > 1 ? 1 : t;
            fx -= t * ex; fy -= t * ey;
            best = smaller(best, fx * fx + fy * fy);
        }
        px = qx; py = qy; have = 1;
    }
    return root(best);
}

/* how a symbol looks: its body (0 a disc, 1 a rounded box, 2 a key), its colours, and its letters' size */
typedef struct look { float wide; int shape; u32 body, rim, ink; float lw, lh, gap, thick; } look;

static int length(const char *s) { int n = 0; while (s[n]) n++; return n; }
static float step_of(const look *k, char c)
{
    return (c == ' ' ? k->lw * 0.6f : c == 'I' || c == '1' ? k->lw * 0.5f : k->lw) + k->gap;
}

/* `draw`: what is written on it (PlayStation's signs, and the Menu and View buttons, have a sign of their own) */
static void look_of(int kind, int code, const char *label, look *k, char *draw)
{
    static const u32 plain = 0xf4f4f4, dark = 0x2a2626;
    int face = code >= 12 && code <= 15, n, i;
    float w = 0;
    copy(draw, label, 24);
    k->shape = face ? 0 : 1;
    k->body = dark; k->rim = 0x8a8686; k->ink = plain;
    k->lw = 0.36f; k->lh = 0.50f; k->gap = 0.15f; k->thick = 0.115f;
    if (kind == DW2_PROMPT_KEYS) {
        k->shape = 2; k->body = 0xf2f2f2; k->rim = 0x8c8884; k->ink = 0x201c1c;
    } else if (kind == DW2_PROMPT_SWITCH) {
        k->body = 0xececec; k->rim = 0x605c5c; k->ink = 0x2a2626;
        if (label[0] && !label[1]) k->shape = label[0] == 'L' || label[0] == 'R' ? 1 : 0;
    } else if (kind == DW2_PROMPT_XBOX && face) {
        static const u32 colour[4] = { 0x4fd06c, 0x4a55f0, 0xf09a3c, 0x35c8f8 };
        k->ink = colour[code - 12];
    }
    if (kind == DW2_PROMPT_PS && face) {
        static const char sign[4] = { 'x', 'O', 's', 't' };
        static const u32 colour[4] = { 0xf0a878, 0x6a6af4, 0xd890e8, 0xa8d850 };
        draw[0] = sign[code - 12]; draw[1] = 0;
        k->ink = colour[code - 12];
        k->lw = 0.46f; k->lh = 0.43f; k->thick = 0.10f;
        if (draw[0] == 't') { k->lw = 0.52f; k->lh = 0.44f; }
    }
    if (label[0] == 'M' && label[1] == 'E' && label[2] == 'N') { draw[0] = 'm'; draw[1] = 0; k->shape = 0; }
    if (label[0] == 'V' && label[1] == 'I' && label[2] == 'E') { draw[0] = 'w'; draw[1] = 0; k->shape = 0; }
    n = length(draw);
    if (n == 1 && (draw[0] == '^' || draw[0] == 'v')) { k->lw = 0.44f; k->lh = 0.50f; }
    if (n == 1 && (draw[0] == '<' || draw[0] == '>' || draw[0] == '+' || draw[0] == '-' || draw[0] == 'm' || draw[0] == 'w')) {
        k->lw = 0.50f; k->lh = 0.44f;
    }
    if (n > 3) { k->lw = 0.30f; k->lh = 0.44f; k->gap = 0.125f; k->thick = 0.095f; }
    for (i = 0; i < n; i++) w += step_of(k, draw[i]);
    w -= k->gap;
    k->wide = k->shape == 0 && n == 1 ? 1.0f : larger(1.0f, w + (k->shape == 2 ? 0.42f : 0.46f));
    if (k->shape == 0 && n > 1) k->shape = 1;
}

/* a symbol painted: its picture is (w - 2) by (h - 2) pixels with one free pixel round it, so that its edge is not cut */
typedef struct symbol { int kind, code, high, tex, w, h; char label[24]; look k; } symbol;

static void symbol_paint(symbol *s, const char *draw)
{
    static u32 px[1024 * 200];
    const look *k = &s->k;
    const int n = length(draw);
    paint p;
    int i, j, c;
    p.px = px;
    p.unit = (float)s->high;
    p.w = (int)(k->wide * p.unit + 0.999f) + 2;
    p.h = s->high + 2;
    if (p.w > 1024) p.w = 1024;
    for (i = 0; i < p.w * p.h; i++) px[i] = k->rim;
    for (j = 0; j < p.h; j++)
        for (i = 0; i < p.w; i++) {
            float x = ((float)i - 0.5f) / p.unit, y = ((float)j - 0.5f) / p.unit, cx = k->wide / 2, at, d, top = 0.5f;
            if (k->shape == 0) {
                d = root((x - cx) * (x - cx) + (y - 0.5f) * (y - 0.5f)) - 0.48f;
                put(&p, i, j, d, k->rim);
                put(&p, i, j, d + 0.05f, k->body);
            } else if (k->shape == 1) {
                d = box(x, y, cx, 0.5f, cx - 0.01f, 0.40f, 0.24f);
                put(&p, i, j, d, k->rim);
                put(&p, i, j, d + 0.05f, k->body);
            } else {                    /* a key: its front edge shows under its top */
                put(&p, i, j, box(x, y, cx, 0.5f, cx - 0.01f, 0.47f, 0.16f), 0x3c3834);
                put(&p, i, j, box(x, y, cx, 0.5f, cx - 0.045f, 0.435f, 0.13f), k->rim);
                put(&p, i, j, box(x, y, cx, 0.445f, cx - 0.045f, 0.38f, 0.13f), k->body);
                top = 0.445f;
            }
            at = -k->gap;
            for (c = 0; c < n; c++) at += step_of(k, draw[c]);
            at = cx - at / 2;
            for (c = 0; c < n; c++) {
                float adv = step_of(k, draw[c]);
                if (x > at - 0.2f && x < at + adv + 0.2f && draw[c] != ' ') {
                    float narrow = (adv - k->gap - k->lw) / 2;
                    if (s->kind == DW2_PROMPT_PS && draw[c] == 'O' && n == 1)
                        d = size_of(root((x - cx) * (x - cx) + (y - top) * (y - top)) - 0.24f);
                    else
                        d = letter(strokes(draw[c]), x, y, at + narrow, top - k->lh / 2 - (draw[c] == 't' ? 0.03f : 0), k->lw,
                                   k->lh);
                    put(&p, i, j, d - k->thick / 2, k->ink);
                }
                at += adv;
            }
        }
    s->w = p.w;
    s->h = p.h;
    s->tex = r_texture_create(p.w, p.h, px);
}

static symbol *symbol_get(int button, int high)
{
    static symbol all[160];
    static int count;
    const char *label = now.label[button];
    int code = now.code[button], i, j;
    char draw[24];
    symbol *s;
    if (high < 16) high = 16;
    if (high > 192) high = 192;
    for (i = 0; i < count; i++) {
        s = &all[i];
        if (s->kind == now.kind && s->code == code && s->high == high) {
            for (j = 0; s->label[j] && s->label[j] == label[j]; j++) {}
            if (s->label[j] == label[j]) return s;
        }
    }
    if (count == (int)(sizeof all / sizeof all[0])) {
        for (i = 0; i < count; i++) if (all[i].tex >= 0) r_texture_free(all[i].tex);
        count = 0;
    }
    s = &all[count++];
    s->kind = now.kind; s->code = code; s->high = high;
    copy(s->label, label, sizeof s->label);
    look_of(now.kind, code, label, &s->k, draw);
    symbol_paint(s, draw);
    return s;
}

/* how many of the game's columns a line's height is: the picture is 4:3 with 640 columns, and 448 lines or (PAL) 512 */
static float columns(void)
{
    return region() >= DW2_REGION_EU ? 640.0f * 3 / (4 * 512) : 640.0f * 3 / (4 * 448);
}

static symbol *symbol_for(int button, float h, int lines)
{
    int scale = dw2_host && dw2_host->gpu ? dw2_host->gpu->option(DW2_OPT_SCALE) : 1;
    return symbol_get(button, (int)(h * (float)(lines * (scale < 1 ? 1 : scale)) + 0.5f));
}

/* a symbol's draw, inside a recording */
static void symbol_draw(const symbol *s, float x, float y, float w, float h, u32 rgba, const u64 *env, int env_n)
{
    r_material m;
    r_vertex v[4];
    u32 c = rgba & 255, i;
    float ex = w / (s->k.wide * (float)s->high), ey = h / (float)s->high;      /* the free pixel's size */
    if (s->tex < 0) return;
    if ((rgba >> 8 & 255) > c) c = rgba >> 8 & 255;
    if ((rgba >> 16 & 255) > c) c = rgba >> 16 & 255;
    if (c > 128) c = 128;               /* the letter's brightness, not its colour */
    c |= c << 8 | c << 16 | (rgba >> 24 > 128 ? 128 : rgba >> 24) << 24;
    __builtin_memset(&m, 0, sizeof m);
    __builtin_memset(v, 0, sizeof v);
    m.set = R_SET_PRIM | R_SET_TEXTURE | R_SET_SAMPLER | R_SET_WRAP | R_SET_BLEND;
    m.prim = R_TRIANGLE_STRIP;
    m.gouraud = m.textured = m.blend_on = m.texels = 1;
    m.context = m.setup = 1;
    m.texture = s->tex;
    m.texfunc = R_MODULATE;
    m.texture_alpha = 1;
    m.sampler = 0x61;                   /* linear */
    m.wrap_u = m.wrap_v = R_CLAMP;
    m.blend_a = R_SRC; m.blend_b = R_DST; m.blend_c = R_SRC_ALPHA; m.blend_d = R_DST; m.blend_fixed = 128;
    for (i = 0; i < 4; i++) {
        v[i].x = i & 1 ? x + (float)(s->w - 1) * ex : x - ex;
        v[i].y = i & 2 ? y + (float)(s->h - 1) * ey : y - ey;
        v[i].z = 65535.0f;
        v[i].rgba = c;
        v[i].u = i & 1 ? (float)s->w : 0;
        v[i].v = i & 2 ? (float)s->h : 0;
        v[i].q = 1;
    }
    r_draw(&m, v, 4);
    if (env) {                          /* the letters' own state again */
        d2_tag(0, 0);
        d2_ads(env, env_n);
        d2_tag_end();
    }
}

float dw2_prompts_symbol(const dw2_prompt_line *line, const void *name, int button, float x, float y, float h, int lines,
                         u32 rgba)
{
    symbol *s;
    float w;
    if (!dw2_prompts_on() || !shown(button)) return 0;
    s = symbol_for(button, h, lines);
    w = s->k.wide * h * (float)lines * columns();
    if (!line) return w;
    if (name) d2_open(name, 9);
    symbol_draw(s, x, y, w, h, rgba, line->env, line->env_n);
    if (name) d2_close(line->packet);
    return w;
}

void dw2_prompts_beside_draw(const dw2_prompt_line *line, const void *name, int beside, float x, float y0, float y1,
                             u32 rgba)
{
    int button = beside - 1;
    /* (the four face buttons: large enough to cover the PS2 pad's own sign, which the pad's picture has there) */
    float h = (y1 - y0) * (button >= 12 ? 1.4f : 1.0f), w = dw2_prompts_symbol(0, 0, button, 0, 0, h, line->lines, 0);
    if (w <= 0 || (now.kind == DW2_PROMPT_PS && now.code[button] == pad_default[button])) return;
    dw2_prompts_symbol(line, name, button, x - w - 3, (y0 + y1 - h) / 2, h, line->lines, rgba);
}

/* ---------------------------------------------------------------- the buttons a text names */

enum { TEXT_MAX = 1024, SAY_MAX = 16 };
enum { SIGN_CROSS = 1, SIGN_CIRCLE, SIGN_SQUARE, SIGN_TRIANGLE, LINE_END = 10 };

/* the characters from `first` to before `end` give way to the symbols of n buttons */
typedef struct say { int first, end, n, button[4]; } say;

/* the text as the search reads it: capitals of plain ASCII, the signs as SIGN_*, any other letter as it is */
static int plain(int c, int option, int r)
{
    if (r == DW2_REGION_JP && !option) {
        if (c >= 0x8260 && c <= 0x8279) return 'A' + c - 0x8260;
        if (c >= 0x8281 && c <= 0x829a) return 'A' + c - 0x8281;
        if (c >= 0x824f && c <= 0x8258) return '0' + c - 0x824f;
        switch (c) {
        case 0x8140: return ' ';
        case 0x8146: return ':';
        case 0x817e: return SIGN_CROSS;
        case 0x819b: case 0x81fc: return SIGN_CIRCLE;
        case 0x81a0: return SIGN_SQUARE;
        case 0x81a2: return SIGN_TRIANGLE;
        }
        return c;
    }
    if (c >= 'a' && c <= 'z') return c - 32;
    if (option) return c;
    if (r >= DW2_REGION_EU)
        return c == 0xbe ? SIGN_CIRCLE : c == 0xbf ? SIGN_CROSS : c == 0xc0 ? SIGN_SQUARE : c == 0xc1 ? SIGN_TRIANGLE : c;
    return c == '{' ? SIGN_CIRCLE : c == '|' ? SIGN_CROSS : c == '}' ? SIGN_SQUARE : c == '~' ? SIGN_TRIANGLE : c;
}

static int in_word(int c, int r)
{
    if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) return 1;
    return r >= DW2_REGION_EU && (c >= 0x80 || (c >= '[' && c <= '^') || (c >= '{' && c <= '}'));    /* (accents) */
}

static int is(const int *s, const char *word)
{
    int i;
    for (i = 0; word[i]; i++) if (s[i] != (unsigned char)word[i]) return 0;
    return i;
}

static int is_wide(const int *s, const unsigned short *word)
{
    int i;
    for (i = 0; word[i]; i++) if (s[i] != word[i]) return 0;
    return i;
}

/* the word before s[i] (one space between) is `word` */
static int after(const int *s, int i, const char *word)
{
    int n = length(word);
    return i > n && s[i - 1] == ' ' && is(&s[i - 1 - n], word);
}

/* s: the text of `count` characters, a LINE_END before it and zeros behind it */
static int find(const int *s, int count, int option, int r, say *out)
{
    static const unsigned short jp_button[] = { 0x837b, 0x835e, 0x8393, 0 };                    /* "botan" */
    static const unsigned short jp_start[] = { 0x8358, 0x835e, 0x815b, 0x8367, 0 };             /* "sutaato" */
    static const unsigned short jp_ways[] = { 0x95fb, 0x8cfc, 0x834c, 0x815b, 0 };              /* "houkou kii" */
    static const unsigned char sign[5] = { 0, B_CROSS, B_CIRCLE, B_SQUARE, B_TRIANGLE };
    static const char *const ways[] = { "DIRECTIONAL BUTTONS", "DIRECTIONAL BUTTON", "TOUCHES DIRECTIONNELLES",
                                        "TOUCHE DIRECTIONNELLE", "RICHTUNGSTASTEN", "RICHTUNGSTASTE" };
    const int keys = now.kind == DW2_PROMPT_KEYS, jp = r == DW2_REGION_JP && !option;
    int i, k, n = 0;
    for (i = 0; i < count && n < SAY_MAX; ) {
        const int *c = &s[i];
        int len = 0, button = -1, all = 0;
        if (*c >= SIGN_CROSS && *c <= SIGN_TRIANGLE) {
            if (!jp || is_wide(c + 1, jp_button)) { len = 1; button = sign[*c]; }
        } else if (jp && is_wide(c, jp_start) && is_wide(c + 4, jp_button)) {
            len = 4; button = B_START;
        } else if (jp && keys && is_wide(c, jp_ways)) {
            len = 4; all = 1;
            if (c[4] == 0x8db6 && c[5] == 0x8945) { len = 6; all = 2; }         /* "left and right" */
            else if (c[4] == 0x8fe3 && c[5] == 0x89ba) { len = 6; all = 3; }    /* "up and down" */
        } else if (in_word(*c, r) && !in_word(c[-1], r)) {
            int e = 1;
            while (in_word(c[e], r)) e++;
            if (e == 2 && (*c == 'L' || *c == 'R') && c[1] >= '1' && c[1] <= '3') {
                static const unsigned char side[2][3] = { { B_L1, B_L2, B_L3 }, { B_R1, B_R2, B_R3 } };
                len = 2; button = side[*c == 'R'][c[1] - '1'];
            } else if (e == 5 && is(c, "START")) {
                if (is(c + 5, " BUTTON") || is(c + 5, "-TASTE") || (option && c[5] == ':') || after(s, i, "PRESS") ||
                    after(s, i, "PUSH") || after(s, i, "TOUCHE")) { len = 5; button = B_START; }
            } else if (e == 6 && is(c, "SELECT")) {
                if (is(c + 6, " BUTTON") || is(c + 6, "-TASTE") || after(s, i, "TOUCHE")) { len = 6; button = B_SELECT; }
            } else if (e == 1 && (*c == 'X' || *c == 'O')) {
                if ((option && (after(s, i, "PUSH") || after(s, i, "WITH") || after(s, i, "AVEC") || after(s, i, "MIT"))) ||
                     after(s, i, "TOUCHE") || is(c + 1, "-TASTE") || is(c + 1, " BUTTON")) {
                    len = 1; button = *c == 'X' ? B_CROSS : B_CIRCLE;
                }
            } else if (keys) {
                for (k = 0; k < (int)(sizeof ways / sizeof ways[0]) && !len; k++) len = is(c, ways[k]);
                all = len != 0;
            }
        }
        if (all && !(shown(B_UP) && shown(B_DOWN) && shown(B_LEFT) && shown(B_RIGHT))) len = 0;
        if (len && !all && !shown(button)) len = 0;
        if (!len) { i++; continue; }
        out[n].first = i;
        if (all) {
            out[n].n = 0;
            if (all != 2) { out[n].button[0] = B_UP; out[n].button[1] = B_DOWN; out[n].n = 2; }
            if (all != 3) { out[n].button[out[n].n++] = B_LEFT; out[n].button[out[n].n++] = B_RIGHT; }
        } else {
            out[n].n = 1;
            out[n].button[0] = button;
            if (keys) {                 /* a key is no button */
                if (is(&c[len], " BUTTON") && !in_word(c[len + 7], r)) len += 7;
                else if (is_wide(&c[len], jp_button)) len += 3;
            }
        }
        i += len;
        out[n++].end = i;
    }
    return n;
}

/* ---------------------------------------------------------------- a text with its symbols */

/* a character: where the game has it, where it goes, and which part of which sprite it is */
typedef struct letter_at { float x0, x1, y0, y1, to0, to1; int glyph, k; } letter_at;

static float word_x(u64 v) { return (float)(v & 0xffff) / 16.0f; }
static float word_y(u64 v) { return (float)(v >> 16 & 0xffff) / 16.0f; }
static u64 with_x(u64 v, float x)
{
    int i = (int)(x * 16.0f + 0.5f);
    return (v & ~0xffffull) | (u64)((u32)i & 0xffff);
}

/* sprite g's characters from k0 to before k1, from x0 to x1 */
static void sprite_draw(const dw2_prompt_line *line, const dw2_prompt_glyph *g, int k0, int k1, float x0, float x1)
{
    u64 w[14];
    int i;
    float u0 = (float)(g->w[3] & 0x3fff), u1 = (float)(g->w[6] & 0x3fff);
    for (i = 0; i < 14; i++) w[i] = g->w[i];
    for (i = 0; i < 4; i++) w[4 + i * 3] = with_x(w[4 + i * 3], i & 1 ? x1 : x0);
    if (k0 > 0 || k1 < g->n)
        for (i = 0; i < 4; i++) {
            float u = u0 + (u1 - u0) * (float)(i & 1 ? k1 : k0) / (float)g->n;
            w[3 + i * 3] = (w[3 + i * 3] & ~0x3fffull) | (u64)(u32)(u + 0.5f);
        }
    if (g->name) d2_open((const char *)g->name + (k0 ? 16 : 0), 9);
    d2_tag(0, 0);
    d2_word(7, w[0]);
    d2_word(0, w[1]);
    for (i = 0; i < 4; i++) {
        d2_word(1, w[2 + i * 3]);
        d2_word(3, w[3 + i * 3]);
        d2_word(5, w[4 + i * 3]);
    }
    d2_tag_end();
    if (g->name) d2_close(line->packet);
}

static int seen(const dw2_prompt_line *line, float x0, float x1)
{
    return !line->period || (x1 > (float)line->from && x0 < (float)(line->from + line->span));
}

static const say *said(const say *what, int found, int place)
{
    int k;
    for (k = 0; k < found; k++) if (place >= what[k].first && place < what[k].end) return &what[k];
    return 0;
}

int dw2_prompts_text(const dw2_prompt_line *line, const dw2_prompt_glyph *g, int n)
{
    static int text[TEXT_MAX + 40];
    static letter_at at[TEXT_MAX];
    static int place[TEXT_MAX];         /* a letter's place in the text (a line's end takes one too) */
    enum { APART = 2 };                 /* the free columns a symbol has beside it, together */
    const int r = region();
    const float size = line->option ? 1.0f : 0.92f, down = line->option ? 0.0f : 0.02f;
    say what[SAY_MAX];
    float right = 0;
    int i, k, count = 0, chars = 1, found, lines = 1, pass;
    if (!dw2_prompts_on()) return 0;
    text[0] = LINE_END;
    for (i = 0; i < n; i++) {
        const u64 *w = g[i].w;
        float x0 = word_x(w[4]), x1 = word_x(w[7]), y0 = word_y(w[4]), y1 = word_y(w[10]);
        if (line->period) { x1 = (float)g[i].x + x1 - x0; x0 = (float)g[i].x; }
        for (k = 0; k < g[i].n; k++) {
            letter_at *a = &at[count];
            if (count == TEXT_MAX || chars >= TEXT_MAX - 1) return 0;
            a->glyph = i; a->k = k; a->y0 = y0; a->y1 = y1;
            a->to0 = a->x0 = x0 + (x1 - x0) * (float)k / (float)g[i].n;
            a->to1 = a->x1 = x0 + (x1 - x0) * (float)(k + 1) / (float)g[i].n;
            if (count && size_of(y0 + y1 - a[-1].y0 - a[-1].y1) > (y1 - y0) * 1.5f) { text[chars++] = LINE_END; lines++; }
            place[count++] = chars - 1;
            text[chars++] = plain(g[i].code[k], line->option, r);
            if (a->x1 > right) right = a->x1;
        }
    }
    if (!count) return 0;
    for (i = 0; i < 40; i++) text[chars + i] = 0;
    found = find(text + 1, chars - 1, line->option, r, what);
    if (!found) return 0;

    /* each line: its letters move by what the symbols before them add */
    if (right < (float)line->left + 632) right = smaller(right + 24, (float)line->left + 632);
    for (i = 0; i < count; ) {
        int end = i + 1, first = i, j;
        float add = 0, all;
        while (end < count && place[end] == place[end - 1] + 1) end++;
        for (j = i; j < end; j++) {
            const say *t = said(what, found, place[j]);
            at[j].to0 = at[j].x0 + add;
            at[j].to1 = at[j].x1 + add;
            if (t) {
                int last = j + t->end - t->first, b;
                float wide = 0, h = (at[j].y1 - at[j].y0) * size;
                for (b = 0; b < t->n; b++) wide += dw2_prompts_symbol(0, 0, t->button[b], 0, 0, h, line->lines, 0) + APART;
                at[j].to1 = at[j].to0 + wide;
                add += wide - ((last < end ? at[last].x0 : at[last - 1].x1) - at[j].x0);
                j = last - 1;
            }
        }
        /* a running line keeps its end's place (it is there when it stops being drawn), a centred one its middle */
        all = line->period ? -add : line->centred && lines == 1 ? -add / 2 : 0;
        for (j = first; j < end; j++) { at[j].to0 += all; at[j].to1 += all; }
        for (j = end - 1; j > first && said(what, found, place[j]) == said(what, found, place[j - 1]) &&
                          said(what, found, place[j]); j--) {}
        if (!line->period && at[j].to1 > right) {                       /* longer than its place: narrower letters */
            float from = at[first].to0, by = (right - from) / (at[j].to1 - from);
            for (j = first; j < end; j++) {
                at[j].to0 = from + (at[j].to0 - from) * by;
                at[j].to1 = from + (at[j].to1 - from) * by;
            }
        }
        i = end;
    }

    for (pass = 0; pass < (line->period ? 2 : 1); pass++) {
        const float move = pass ? (float)line->period : 0;
        for (i = 0; i < count; ) {
            const dw2_prompt_glyph *q = &g[at[i].glyph];
            const say *t = said(what, found, place[i]);
            int j = i + 1;
            if (t) {
                float x = at[i].to0 + move, h = (at[i].y1 - at[i].y0) * size, whole = 0, by;
                float y = at[i].y0 + (at[i].y1 - at[i].y0) * ((1 - size) / 2 + down);
                int b;
                for (b = 0; b < t->n; b++) whole += dw2_prompts_symbol(0, 0, t->button[b], 0, 0, h, line->lines, 0) + APART;
                by = (at[i].to1 - at[i].to0) / whole;
                for (b = 0; b < t->n; b++) {
                    const symbol *s = symbol_for(t->button[b], h, line->lines);
                    float w = s->k.wide * h * (float)line->lines * columns() * by;
                    if (seen(line, x, x + w)) {
                        if (q->name) d2_open((const char *)q->name + 32 + b * 16, 9);
                        symbol_draw(s, x + by * APART / 2, y, w, h, (u32)q->w[2], line->env, line->env_n);
                        if (q->name) d2_close(line->packet);
                    }
                    x += w + by * APART;
                }
                while (j < count && said(what, found, place[j]) == t) j++;
            } else {                    /* as many of the sprite's characters as moved alike */
                while (j < count && at[j].glyph == at[i].glyph && !said(what, found, place[j]) &&
                       size_of(at[j].to0 - at[j - 1].to1) < 0.03f) j++;
                if (seen(line, at[i].to0 + move, at[j - 1].to1 + move))
                    sprite_draw(line, q, at[i].k, at[j - 1].k + 1, at[i].to0 + move, at[j - 1].to1 + move);
            }
            i = j;
        }
    }
    return 1;
}
