/* port/src/texstore.c: the game's textures and palettes kept as it uploads them (PC build only; native plan Step 5).

   The game uploads every texture and palette with a host-to-GS image transfer (005_texture's loaders, the opening's
   CTexture), and reads each in the format and buffer width it was written with (DW2_TEXSURVEY, 2026-12-01). Every
   palette load and all but three texture decodes of a Free Mode run and the opening read only what such uploads
   wrote (DW2_TEXPROV, 2026-12-02; the three are frame-buffer effects). So a texture or palette can be found without
   the GS's memory: here a "surface" is one buffer the game uploads into (its base block, width in 64-pixel units and
   format), its texels kept row by row as uploaded; a read names a base, width and format, and is placed in the
   surface of the same width and format that it lies in, by whole pages and then by the block's place in its page
   (the GS's block order, a table per format: the game names palettes by block). A texel nothing uploaded reads 0.

   Until the GS model goes this is a check: DW2_TEXSTORE=check reads every decoded texel and palette entry from here
   as well and counts and logs where the two differ (tst_check). */
typedef unsigned int u32;
typedef unsigned char u8;
void *dw2_big_alloc(unsigned int size);
void dw2_log(const char *a, const char *b);
int snprintf(char *out, unsigned int size, const char *format, ...);
char *getenv(const char *name);

static const u8 block32[4][8] = { { 0, 1, 4, 5, 16, 17, 20, 21 }, { 2, 3, 6, 7, 18, 19, 22, 23 },
                                  { 8, 9, 12, 13, 24, 25, 28, 29 }, { 10, 11, 14, 15, 26, 27, 30, 31 } };
static const u8 block16[8][4] = { { 0, 2, 8, 10 }, { 1, 3, 9, 11 }, { 4, 6, 12, 14 }, { 5, 7, 13, 15 },
                                  { 16, 18, 24, 26 }, { 17, 19, 25, 27 }, { 20, 22, 28, 30 }, { 21, 23, 29, 31 } };

/* a format's page (pixels) and block (pixels), and which table orders its blocks (0: block32, 1: block16) */
static int geometry(u32 psm, int *pw, int *ph, int *bw_, int *bh_, int *tab)
{
    switch (psm) {
    case 0x00: case 0x01: *pw = 64; *ph = 32; *bw_ = 8; *bh_ = 8; *tab = 0; return 1;     /* CT32, CT24 */
    case 0x02: *pw = 64; *ph = 64; *bw_ = 16; *bh_ = 8; *tab = 1; return 1;               /* CT16 */
    case 0x13: *pw = 128; *ph = 64; *bw_ = 16; *bh_ = 16; *tab = 0; return 1;             /* T8 */
    case 0x14: *pw = 128; *ph = 128; *bw_ = 32; *bh_ = 16; *tab = 1; return 1;            /* T4 */
    }
    return 0;
}

#define SURFACES 512
typedef struct { u32 bp, bw, psm, w, h, *px, *seq; int used; } surface;
static surface *surfs;
static int nsurfs;

/* the place of block b of a page, in pixels from the page's corner */
static void block_at(int tab, u32 b, int bw_, int bh_, int *x, int *y)
{
    int i, j, rows = tab ? 8 : 4, cols = tab ? 4 : 8;
    for (j = 0; j < rows; j++)
        for (i = 0; i < cols; i++)
            if ((tab ? block16[j][i] : block32[j][i]) == b) {
                *x = i * bw_;
                *y = j * bh_;
                return;
            }
    *x = *y = 0;
}

/* (base bp, width bw, format psm) as a place in surface s: the pixel offset, or 0 if it does not lie in it */
static int place(const surface *s, u32 bp, int *ox, int *oy)
{
    int pw, ph, bw_, bh_, tab, ppr, bx, by;
    u32 d, page;
    if (bp < s->bp || !geometry(s->psm, &pw, &ph, &bw_, &bh_, &tab))
        return 0;
    d = bp - s->bp;
    ppr = (int)((s->psm == 0x13 || s->psm == 0x14) ? s->bw / 2 : s->bw);
    if (ppr < 1) ppr = 1;
    if (d >= (s->h / (u32)ph + 1) * (u32)ppr * 32)
        return 0;                               /* (beyond the rows it holds) */
    page = d / 32;
    block_at(tab, d % 32, bw_, bh_, &bx, &by);
    *ox = (int)(page % (u32)ppr) * pw + bx;
    *oy = (int)(page / (u32)ppr) * ph + by;
    return 1;
}

/* (x, y) of a read placed in surface s (ox, oy from place()), wrapped past the buffer's width as the GS goes on in
   the next row of pages; 0 if it lies outside what the surface holds */
static int locate(const surface *s, int ox, int oy, u32 x, u32 y, u32 *at)
{
    u32 sx = (u32)ox + x, sy = (u32)oy + y;
    if (sx >= s->w) {
        int pw, ph, bw_, bh_, tab;
        u32 ppr = (s->psm == 0x13 || s->psm == 0x14) ? s->bw / 2 : s->bw, page;
        geometry(s->psm, &pw, &ph, &bw_, &bh_, &tab);
        if (ppr < 1) ppr = 1;
        page = sx / (u32)pw + (sy / (u32)ph) * ppr;
        sx = (page % ppr) * (u32)pw + sx % (u32)pw;
        sy = (page / ppr) * (u32)ph + sy % (u32)ph;
    }
    if (sx >= s->w || sy >= s->h)
        return 0;
    *at = sy * s->w + sx;
    return 1;
}

static u32 put_seq;                             /* every stored texel's write gets the next number */

/* an uploaded texel: transfer base dbp, width dbw, format dpsm, at (x, y) of that buffer */
void tst_put(u32 dpsm, u32 dbp, u32 dbw, u32 x, u32 y, u32 v)
{
    static surface *last;
    surface *s;
    if (!surfs)
        surfs = dw2_big_alloc(SURFACES * sizeof *surfs);
    s = last;
    if (!s || s->bp != dbp || s->bw != dbw || s->psm != dpsm) {
        int i;
        s = 0;
        for (i = 0; i < nsurfs; i++)
            if (surfs[i].used && surfs[i].bp == dbp && surfs[i].bw == dbw && surfs[i].psm == dpsm)
                s = &surfs[i];
        if (!s) {
            int pw, ph, bw_, bh_, tab;
            if (nsurfs == SURFACES || !geometry(dpsm, &pw, &ph, &bw_, &bh_, &tab))
                return;
            s = &surfs[nsurfs++];
            s->bp = dbp; s->bw = dbw; s->psm = dpsm; s->used = 1;
            s->w = (dbw ? dbw : 1) * 64; s->h = 0; s->px = 0; s->seq = 0;
        }
        last = s;
    }
    if (x >= s->w || y >= 2048)
        return;
    if (y >= s->h) {                            /* rows grow in steps of 64 */
        u32 nh = (y + 64) & ~63u, *np = dw2_big_alloc(s->w * nh * 4), *ns = dw2_big_alloc(s->w * nh * 4), r;
        for (r = 0; r < s->h; r++) {
            __builtin_memcpy(np + r * s->w, s->px + r * s->w, s->w * 4);
            __builtin_memcpy(ns + r * s->w, s->seq + r * s->w, s->w * 4);
        }
        s->px = np;                             /* (the old rows are not given back: surfaces only grow) */
        s->seq = ns;
        s->h = nh;
    }
    s->px[y * s->w + x] = v;
    s->seq[y * s->w + x] = ++put_seq;
}

/* a texel of the texture or palette at (base bp, width bw, format psm), (x, y): of all the surfaces of that format
   (and that width, unless `any_width`: a palette lies in one block, where the width changes nothing) that the read
   lies in, the one written last there; *found 0 if the read lies in none */
u32 tst_get(u32 psm, u32 bp, u32 bw, u32 x, u32 y, int *found, int any_width)
{
    u32 best = 0, v = 0;
    int i;
    *found = 0;
    for (i = 0; surfs && i < nsurfs; i++) {
        surface *s = &surfs[i];
        int ox, oy;
        u32 at;
        if (!s->used || s->psm != psm || (!any_width && s->bw != bw) || !place(s, bp, &ox, &oy))
            continue;
        if (!locate(s, ox, oy, x, y, &at))
            continue;
        *found = 1;
        if (s->seq[at] > best) {
            best = s->seq[at];
            v = s->px[at];
        }
    }
    return v;
}

/* DW2_TEXSTORE=check: a texel the GS model gave as `want` and the store as `got` */
static int check_on = -1;
int tst_checking(void)
{
    if (check_on < 0) {
        const char *e = getenv("DW2_TEXSTORE");
        check_on = e && e[0] == 'c';
    }
    return check_on;
}
void tst_check(int kind, u32 psm, u32 bp, u32 bw, u32 x, u32 y, u32 want)
{
    static u32 n[2], bad[2], missing[2], told;
    int found;
    u32 got = tst_get(psm, bp, bw, x, y, &found, kind == 1);
    n[kind]++;
    if (!found && want == 0)
        ;                                       /* (never uploaded, read as 0 by both) */
    else if (!found)
        missing[kind]++;
    else if (got != want)
        bad[kind]++;
    if ((!found && want) || (found && got != want)) {
        static u32 seen[2][12][3];                 /* (a few bases, formats and widths of each kind, once each) */
        int k;
        for (k = 0; k < 12 && seen[kind][k][2] && (seen[kind][k][0] != bp || seen[kind][k][1] != (psm << 8 | bw)); k++)
            ;
        if (k < 12 && !seen[kind][k][2] && told++ < 40) {
            seen[kind][k][0] = bp;
            seen[kind][k][1] = psm << 8 | bw;
            seen[kind][k][2] = 1;
            char line[160];
            snprintf(line, sizeof line, "%s at base %x width %u format %x (%u, %u): the model %x, the store %x%s",
                     kind ? "palette" : "texel", bp, bw, psm, x, y, want, got, found ? "" : " (not uploaded)");
            dw2_log("texstore check: ", line);
        }
    }
    if ((n[0] + n[1]) % 5000000 == 1) {
        char line[160];
        snprintf(line, sizeof line, "texels %u (%u differ, %u not found), palette entries %u (%u differ, %u not found)",
                 n[0], bad[0], missing[0], n[1], bad[1], missing[1]);
        dw2_log("texstore check: ", line);
    }
}
