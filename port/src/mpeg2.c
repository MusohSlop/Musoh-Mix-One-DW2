/* port/src/mpeg2.c: MPEG-2 video decoder for the game's movies (PC build only).

   The movies (MOVIE/*.PSS, docs/pc_port/disc_inventory.md 3.5) are MPEG-2 main profile at main level, 4:2:0,
   640 x 480 at 30 frames a second, coded as interlaced frame pictures: I, P and B pictures, frame and field
   motion compensation, frame and field DCT, the alternate scan, the non-linear quantiser scale, 10-bit intra DC
   and the second intra coefficient table (B-15). On the PS2 the game's libmpeg decodes them with the IPU; this
   decoder replaces that path (BUILD_PLAN section 8). It decodes what those streams use and no more: frame
   pictures only (a field picture is reported and skipped), no dual-prime prediction, no scalability.

   Written from ISO/IEC 13818-2: the variable-length code tables are built from the code words of its annex B,
   the reconstruction follows clause 7. dw2_mpeg_decode takes a piece of the elementary stream that holds whole
   pictures (movie.c cuts it at picture boundaries) and hands every finished frame, in display order, to a
   callback as three planes. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

void *dw2_big_alloc(unsigned int size);
void dw2_log(const char *a, const char *b);

enum { MB_QUANT = 1, MB_FWD = 2, MB_BWD = 4, MB_PATTERN = 8, MB_INTRA = 16 };
enum { MC_FIELD = 1, MC_FRAME = 2, MC_DMV = 3 };
enum { PIC_I = 1, PIC_P = 2, PIC_B = 3 };

typedef void (*dw2_mpeg_out)(const u8 *y, const u8 *cb, const u8 *cr, int w, int h, int stride, void *ctx);

/* ---------------------------------------------------------------- bits */

typedef struct { const u8 *d; u32 pos, end; } br;          /* positions in bits; the data has 8 bytes of padding */

static __inline__ u32 show(const br *b, int n)             /* the next n bits, n <= 24 */
{
    const u8 *p = b->d + (b->pos >> 3);
    u32 w = (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
    return (w << (b->pos & 7)) >> (32 - n);
}
static __inline__ void skip(br *b, int n) { b->pos += (u32)n; }
static __inline__ u32 get(br *b, int n) { u32 v = show(b, n); b->pos += (u32)n; return v; }
static __inline__ u32 get1(br *b) { u32 v = (b->d[b->pos >> 3] >> (7 - (b->pos & 7))) & 1; b->pos++; return v; }

/* ---------------------------------------------------------------- tables

   A table is indexed by the next `bits` bits; an entry is the code's length in bits 24-31 and its value below
   (0 = no such code). The specifications are "code:value" lists from annex B. */

static struct {
    int ready, conflicts;
    u32 *mba, *mbi, *mbp, *mbb, *cbp, *mvc, *dcl, *dcc, *dct0, *dct1;
    u8 *clip;                              /* clip[v + 512] = v limited to 0..255, v in -512..767 */
} T;

static void vlc_code(u32 *tab, int bits, const char *code, int len, u32 val)
{
    u32 v = 0, lo, n, i;
    int k;
    for (k = 0; k < len; k++)
        v = (v << 1) | (u32)(code[k] == '1');
    lo = v << (bits - len);
    n = 1u << (bits - len);
    for (i = 0; i < n; i++) {
        if (tab[lo + i])
            T.conflicts++;
        tab[lo + i] = ((u32)len << 24) | val;
    }
}

static u32 *vlc_table(int bits, const char *spec)
{
    u32 *tab = dw2_big_alloc((1u << bits) * 4);
    const char *p = spec;
    u32 i;
    for (i = 0; i < (1u << bits); i++)
        tab[i] = 0;
    while (*p) {
        const char *code = p;
        int len = 0;
        u32 val = 0;
        while (*p == '0' || *p == '1') { p++; len++; }
        if (*p == ':') p++;
        while (*p >= '0' && *p <= '9') val = val * 10 + (u32)(*p++ - '0');
        vlc_code(tab, bits, code, len, val);
        while (*p == ' ') p++;
    }
    return tab;
}

/* B-1: macroblock address increment (34 = escape, 35 = MPEG-1 stuffing) */
static const char spec_mba[] =
    "1:1 011:2 010:3 0011:4 0010:5 00011:6 00010:7 0000111:8 0000110:9 00001011:10 00001010:11 00001001:12 "
    "00001000:13 00000111:14 00000110:15 0000010111:16 0000010110:17 0000010101:18 0000010100:19 0000010011:20 "
    "0000010010:21 00000100011:22 00000100010:23 00000100001:24 00000100000:25 00000011111:26 00000011110:27 "
    "00000011101:28 00000011100:29 00000011011:30 00000011010:31 00000011001:32 00000011000:33 00000001000:34 "
    "00000001111:35";
/* B-2, B-3, B-4: macroblock type as MB_ flags */
static const char spec_mbi[] = "1:16 01:17";
static const char spec_mbp[] = "1:10 01:8 001:2 00011:16 00010:11 00001:9 000001:17";
static const char spec_mbb[] = "10:6 11:14 010:4 011:12 0010:2 0011:10 00011:16 00010:15 000011:11 000010:13 000001:17";
/* B-9: coded block pattern (value + 1, so that pattern 0 is not "no code") */
static const char spec_cbp[] =
    "111:61 1101:5 1100:9 1011:17 1010:33 10011:13 10010:49 10001:21 10000:41 01111:29 01110:45 01101:53 01100:57 "
    "01011:2 01010:62 01001:3 01000:63 001111:25 001110:37 001101:4 001100:64 0010111:6 0010110:10 0010101:18 "
    "0010100:34 0010011:7 0010010:11 0010001:19 0010000:35 00011111:8 00011110:12 00011101:20 00011100:36 "
    "00011011:14 00011010:50 00011001:22 00011000:42 00010111:15 00010110:51 00010101:23 00010100:43 00010011:16 "
    "00010010:52 00010001:24 00010000:44 00001111:26 00001110:38 00001101:27 00001100:39 00001011:30 00001010:46 "
    "00001001:54 00001000:58 00000111:31 00000110:47 00000101:55 00000100:59 000000111:32 000000110:48 "
    "000000101:56 000000100:60 000000011:28 000000010:40 000000001:1";
/* B-10: motion code magnitude + 1 (the sign bit follows a non-zero code) */
static const char spec_mvc[] =
    "1:1 01:2 001:3 0001:4 000011:5 0000101:6 0000100:7 0000011:8 000001011:9 000001010:10 000001001:11 "
    "0000010001:12 0000010000:13 0000001111:14 0000001110:15 0000001101:16 0000001100:17";
/* B-12, B-13: DC size + 1 */
static const char spec_dcl[] = "100:1 00:2 01:3 101:4 110:5 1110:6 11110:7 111110:8 1111110:9 11111110:10 111111110:11 111111111:12";
static const char spec_dcc[] = "00:1 01:2 10:3 110:4 1110:5 11110:6 111110:7 1111110:8 11111110:9 111111110:10 1111111110:11 1111111111:12";

/* B-14, DCT coefficients table zero, as run * 256 + level; 16384 = end of block, 16640 = escape. Without the
   sign bit. The first coefficient of a non-intra block reads "1" as run 0 level 1 instead of these two-bit codes. */
static const char spec_dct0[] =
    "10:16384 11:1 011:257 0100:2 0101:513 00101:3 00111:769 00110:1025 000110:258 000111:1281 000101:1537 "
    "000100:1793 0000110:4 0000100:514 0000111:2049 0000101:2305 000001:16640 00100110:5 00100001:6 00100101:259 "
    "00100100:770 00100111:2561 00100011:2817 00100010:3073 00100000:3329 0000001010:7 0000001100:260 "
    "0000001011:515 0000001111:1026 0000001001:1282 0000001110:3585 0000001101:3841 0000001000:4097 "
    "000000011101:8 000000011000:9 000000010011:10 000000010000:11 000000011011:261 000000010100:516 "
    "000000011100:771 000000010010:1027 000000011110:1538 000000010101:1794 000000010001:2050 000000011111:4353 "
    "000000011010:4609 000000011001:4865 000000010111:5121 000000010110:5377 0000000011010:12 0000000011001:13 "
    "0000000011000:14 0000000010111:15 0000000010110:262 0000000010101:263 0000000010100:517 0000000010011:772 "
    "0000000010010:1283 0000000010001:2306 0000000010000:2562 0000000011111:5633 0000000011110:5889 "
    "0000000011101:6145 0000000011100:6401 0000000011011:6657 00000000011111:16 00000000011110:17 "
    "00000000011101:18 00000000011100:19 00000000011011:20 00000000011010:21 00000000011001:22 00000000011000:23 "
    "00000000010111:24 00000000010110:25 00000000010101:26 00000000010100:27 00000000010011:28 00000000010010:29 "
    "00000000010001:30 00000000010000:31 000000000011000:32 000000000010111:33 000000000010110:34 "
    "000000000010101:35 000000000010100:36 000000000010011:37 000000000010010:38 000000000010001:39 "
    "000000000010000:40 000000000011111:264 000000000011110:265 000000000011101:266 000000000011100:267 "
    "000000000011011:268 000000000011010:269 000000000011001:270 0000000000010011:271 0000000000010010:272 "
    "0000000000010001:273 0000000000010000:274 0000000000010100:1539 0000000000011010:2818 0000000000011001:3074 "
    "0000000000011000:3330 0000000000010111:3586 0000000000010110:3842 0000000000010101:4098 "
    "0000000000011111:6913 0000000000011110:7169 0000000000011101:7425 0000000000011100:7681 "
    "0000000000011011:7937";
/* B-15, table one: its codes above 0000 0001; from there down it is table zero */
static const char spec_dct1[] =
    "0110:16384 10:1 010:257 110:2 00101:513 0111:3 00111:769 000110:1025 00110:258 000111:1281 0000110:1537 "
    "0000100:1793 11100:4 0000111:514 0000101:2049 1111000:2305 000001:16640 11101:5 000101:6 1111001:259 "
    "00100110:770 1111010:2561 00100001:2817 00100101:3073 00100100:3329 000100:7 00100111:260 11111100:515 "
    "11111101:1026 000000100:1282 000000101:3585 000000111:3841 0000001101:4097 1111011:8 1111100:9 00100011:10 "
    "00100010:11 00100000:261 0000001100:516 11111010:12 11111011:13 11111110:14 11111111:15";

static void tables(void)
{
    u32 i;
    int v;
    if (T.ready)
        return;
    T.mba = vlc_table(11, spec_mba);
    T.mbi = vlc_table(2, spec_mbi);
    T.mbp = vlc_table(6, spec_mbp);
    T.mbb = vlc_table(6, spec_mbb);
    T.cbp = vlc_table(9, spec_cbp);
    T.mvc = vlc_table(10, spec_mvc);
    T.dcl = vlc_table(9, spec_dcl);
    T.dcc = vlc_table(10, spec_dcc);
    T.dct0 = vlc_table(16, spec_dct0);
    T.dct1 = vlc_table(16, spec_dct1);
    for (i = 0; i < 512; i++)              /* codes 0000 0001 x and below are shared */
        T.dct1[i] = T.dct0[i];
    T.clip = dw2_big_alloc(1280);
    for (v = -512; v < 768; v++)
        T.clip[v + 512] = (u8)(v < 0 ? 0 : v > 255 ? 255 : v);
    if (T.conflicts)
        dw2_log("mpeg2: the code tables overlap (a table is wrong)", 0);
    T.ready = 1;
}

int dw2_mpeg_table_conflicts(void) { tables(); return T.conflicts; }

static const u8 zigzag[64] = {
    0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63 };
static const u8 altscan[64] = {
    0, 8, 16, 24, 1, 9, 2, 10, 17, 25, 32, 40, 48, 56, 57, 49, 41, 33, 26, 18, 3, 11, 4, 12, 19, 27, 34, 42, 50, 58, 35, 43,
    51, 59, 20, 28, 5, 13, 6, 14, 21, 29, 36, 44, 52, 60, 37, 45, 53, 61, 22, 30, 7, 15, 23, 31, 38, 46, 54, 62, 39, 47, 55, 63 };
static const u8 default_intra[64] = {
    8, 16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37, 19, 22, 26, 27, 29, 34, 34, 38, 22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58, 26, 27, 29, 34, 38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83 };
static const u8 nonlinear_scale[32] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 14, 16, 18, 20, 22, 24, 28, 32, 36, 40, 44, 48, 52, 56, 64, 72, 80, 88, 96, 104, 112 };

/* ---------------------------------------------------------------- state */

static struct {
    int w, h, mbw, mbh, stride, cstride;   /* coded size (multiples of 16) and the planes' strides */
    int disp_w, disp_h;
    int have_seq, mpeg2, rate;             /* rate: the frame rate code (4 = 29.97, 5 = 30) */
    u8 intra_q[64], inter_q[64];
    /* the picture */
    int type, f[2][2], dc_prec, structure, fpfd, conceal, qtype, ivlc, alt;
    int pic_open, pic_ok;
    /* frames: three sets of planes; two references and one for B pictures */
    u8 *plane[3][3];
    int ref_old, ref_new, cur, refs;       /* refs: reference frames decoded so far (0, 1, 2 = both there) */
    int held;                              /* the newest reference frame has not been shown yet */
    /* slice state */
    int qscale, dc_pred[3], pmv[2][2][2], fsel[2][2], last_type;
    s16 block[64];
    dw2_mpeg_out out;
    void *out_ctx;
    int frames_out, warned;
} M;

static int qscale_of(u32 code) { return M.qtype ? nonlinear_scale[code & 31] : (int)(code & 31) * 2; }

/* ---------------------------------------------------------------- inverse DCT (the Chen-Wang integer algorithm) */

#define W1 2841
#define W2 2676
#define W3 2408
#define W5 1609
#define W6 1108
#define W7 565

static void idct_row(s16 *b)
{
    int x0, x1, x2, x3, x4, x5, x6, x7, x8;
    x1 = b[4] << 11; x2 = b[6]; x3 = b[2]; x4 = b[1]; x5 = b[7]; x6 = b[5]; x7 = b[3];
    if (!(x1 | x2 | x3 | x4 | x5 | x6 | x7)) {
        b[0] = b[1] = b[2] = b[3] = b[4] = b[5] = b[6] = b[7] = (s16)(b[0] << 3);
        return;
    }
    x0 = (b[0] << 11) + 128;
    x8 = W7 * (x4 + x5);
    x4 = x8 + (W1 - W7) * x4;
    x5 = x8 - (W1 + W7) * x5;
    x8 = W3 * (x6 + x7);
    x6 = x8 - (W3 - W5) * x6;
    x7 = x8 - (W3 + W5) * x7;
    x8 = x0 + x1;
    x0 -= x1;
    x1 = W6 * (x3 + x2);
    x2 = x1 - (W2 + W6) * x2;
    x3 = x1 + (W2 - W6) * x3;
    x1 = x4 + x6;
    x4 -= x6;
    x6 = x5 + x7;
    x5 -= x7;
    x7 = x8 + x3;
    x8 -= x3;
    x3 = x0 + x2;
    x0 -= x2;
    x2 = (181 * (x4 + x5) + 128) >> 8;
    x4 = (181 * (x4 - x5) + 128) >> 8;
    b[0] = (s16)((x7 + x1) >> 8);
    b[1] = (s16)((x3 + x2) >> 8);
    b[2] = (s16)((x0 + x4) >> 8);
    b[3] = (s16)((x8 + x6) >> 8);
    b[4] = (s16)((x8 - x6) >> 8);
    b[5] = (s16)((x0 - x4) >> 8);
    b[6] = (s16)((x3 - x2) >> 8);
    b[7] = (s16)((x7 - x1) >> 8);
}

static __inline__ s16 lim9(int v) { return (s16)(v < -256 ? -256 : v > 255 ? 255 : v); }

static void idct_col(s16 *b)
{
    int x0, x1, x2, x3, x4, x5, x6, x7, x8;
    x1 = b[8 * 4] << 8; x2 = b[8 * 6]; x3 = b[8 * 2]; x4 = b[8 * 1]; x5 = b[8 * 7]; x6 = b[8 * 5]; x7 = b[8 * 3];
    if (!(x1 | x2 | x3 | x4 | x5 | x6 | x7)) {
        b[0] = b[8] = b[16] = b[24] = b[32] = b[40] = b[48] = b[56] = lim9((b[0] + 32) >> 6);
        return;
    }
    x0 = (b[0] << 8) + 8192;
    x8 = W7 * (x4 + x5) + 4;
    x4 = (x8 + (W1 - W7) * x4) >> 3;
    x5 = (x8 - (W1 + W7) * x5) >> 3;
    x8 = W3 * (x6 + x7) + 4;
    x6 = (x8 - (W3 - W5) * x6) >> 3;
    x7 = (x8 - (W3 + W5) * x7) >> 3;
    x8 = x0 + x1;
    x0 -= x1;
    x1 = W6 * (x3 + x2) + 4;
    x2 = (x1 - (W2 + W6) * x2) >> 3;
    x3 = (x1 + (W2 - W6) * x3) >> 3;
    x1 = x4 + x6;
    x4 -= x6;
    x6 = x5 + x7;
    x5 -= x7;
    x7 = x8 + x3;
    x8 -= x3;
    x3 = x0 + x2;
    x0 -= x2;
    x2 = (181 * (x4 + x5) + 128) >> 8;
    x4 = (181 * (x4 - x5) + 128) >> 8;
    b[8 * 0] = lim9((x7 + x1) >> 14);
    b[8 * 1] = lim9((x3 + x2) >> 14);
    b[8 * 2] = lim9((x0 + x4) >> 14);
    b[8 * 3] = lim9((x8 + x6) >> 14);
    b[8 * 4] = lim9((x8 - x6) >> 14);
    b[8 * 5] = lim9((x0 - x4) >> 14);
    b[8 * 6] = lim9((x3 - x2) >> 14);
    b[8 * 7] = lim9((x7 - x1) >> 14);
}

static void idct(s16 *b)
{
    int i;
    for (i = 0; i < 8; i++)
        idct_row(b + 8 * i);
    for (i = 0; i < 8; i++)
        idct_col(b + i);
}

/* ---------------------------------------------------------------- blocks */

/* the coefficients of one block into M.block, dequantised (7.4), saturated and with mismatch control; 0 on an
   error in the stream */
static int block_coeffs(br *b, int intra, int cc)
{
    const u8 *scan = M.alt ? altscan : zigzag;
    const u8 *q = intra ? M.intra_q : M.inter_q;
    const u32 *tab = (intra && M.ivlc) ? T.dct1 : T.dct0;
    s16 *blk = M.block;
    int i = 0, sum = 0, k;
    for (k = 0; k < 64; k++)
        blk[k] = 0;
    if (intra) {
        u32 e = cc ? T.dcc[show(b, 10)] : T.dcl[show(b, 9)];
        int size, diff = 0;
        if (!e)
            return 0;
        skip(b, (int)(e >> 24));
        size = (int)(e & 0xff) - 1;
        if (size) {
            diff = (int)get(b, size);
            if (diff < (1 << (size - 1)))
                diff -= (1 << size) - 1;
        }
        M.dc_pred[cc] += diff;
        blk[0] = (s16)(M.dc_pred[cc] << (3 - M.dc_prec));
        sum = blk[0];
        i = 1;
    }
    for (;; i++) {
        int run, level, sign, v, j;
        u32 e;
        if (!intra && i == 0 && show(b, 1)) {          /* the first coefficient of a non-intra block: 1s */
            skip(b, 1);
            run = 0;
            level = 1;
            sign = (int)get1(b);
        } else {
            e = tab[show(b, 16)];
            if (!e)
                return 0;
            skip(b, (int)(e >> 24));
            run = (int)((e >> 8) & 0xff);
            level = (int)(e & 0xff);
            if (run == 64)
                break;                                 /* end of block */
            if (run == 65) {                           /* escape: 6 bits of run, 12 of signed level */
                run = (int)get(b, 6);
                level = (int)get(b, 12);
                if (!(level & 2047))
                    return 0;
                sign = level >= 2048;
                if (sign)
                    level = 4096 - level;
            } else {
                sign = (int)get1(b);
            }
        }
        i += run;
        if (i >= 64)
            return 0;
        j = scan[i];
        if (intra)
            v = (level * M.qscale * q[j]) >> 4;
        else
            v = ((2 * level + 1) * M.qscale * q[j]) >> 5;
        if (v > 2047)
            v = sign ? 2048 : 2047;
        blk[j] = (s16)(sign ? -v : v);
        sum += blk[j];
    }
    if (!(sum & 1))
        blk[63] ^= 1;                                  /* mismatch control */
    return 1;
}

static void block_put(u8 *dst, int stride)
{
    const s16 *s = M.block;
    const u8 *clip = T.clip + 512;
    int x, y;
    for (y = 0; y < 8; y++, dst += stride, s += 8)
        for (x = 0; x < 8; x++)
            dst[x] = clip[s[x]];
}

static void block_add(u8 *dst, int stride)
{
    const s16 *s = M.block;
    const u8 *clip = T.clip + 512;
    int x, y;
    for (y = 0; y < 8; y++, dst += stride, s += 8)
        for (x = 0; x < 8; x++)
            dst[x] = clip[dst[x] + s[x]];
}

/* ---------------------------------------------------------------- motion compensation (7.6) */

/* one w x h block from a plane of pw x ph samples with row distance sstride, at (x, y) displaced by (dx, dy) half
   samples; `avg` averages with what dst holds (the second prediction of a B macroblock) */
static void mc(const u8 *src, int sstride, int pw, int ph, u8 *dst, int dstride, int w, int h, int x, int y, int dx,
               int dy, int avg)
{
    int xi = x + (dx >> 1), yi = y + (dy >> 1), xh = dx & 1, yh = dy & 1, i, j;
    if (xi < 0 || yi < 0 || xi + w + xh > pw || yi + h + yh > ph) {
        /* a vector that leaves the picture: not allowed, but a damaged stream must not read outside the plane */
        for (j = 0; j < h; j++, dst += dstride)
            for (i = 0; i < w; i++) {
                int x0 = xi + i, y0 = yi + j, x1 = x0 + xh, y1 = y0 + yh, v;
                x0 = x0 < 0 ? 0 : x0 >= pw ? pw - 1 : x0; x1 = x1 < 0 ? 0 : x1 >= pw ? pw - 1 : x1;
                y0 = y0 < 0 ? 0 : y0 >= ph ? ph - 1 : y0; y1 = y1 < 0 ? 0 : y1 >= ph ? ph - 1 : y1;
                v = (src[y0 * sstride + x0] + src[y0 * sstride + x1] + src[y1 * sstride + x0] + src[y1 * sstride + x1] + 2) >> 2;
                dst[i] = (u8)(avg ? (dst[i] + v + 1) >> 1 : v);
            }
        return;
    }
    {
        const u8 *s = src + yi * sstride + xi;
        const u8 *s2 = s + sstride;
        for (j = 0; j < h; j++, s += sstride, s2 += sstride, dst += dstride) {
            if (!xh && !yh) {
                if (avg) for (i = 0; i < w; i++) dst[i] = (u8)((dst[i] + s[i] + 1) >> 1);
                else for (i = 0; i < w; i++) dst[i] = s[i];
            } else if (xh && !yh) {
                if (avg) for (i = 0; i < w; i++) dst[i] = (u8)((dst[i] + ((s[i] + s[i + 1] + 1) >> 1) + 1) >> 1);
                else for (i = 0; i < w; i++) dst[i] = (u8)((s[i] + s[i + 1] + 1) >> 1);
            } else if (!xh) {
                if (avg) for (i = 0; i < w; i++) dst[i] = (u8)((dst[i] + ((s[i] + s2[i] + 1) >> 1) + 1) >> 1);
                else for (i = 0; i < w; i++) dst[i] = (u8)((s[i] + s2[i] + 1) >> 1);
            } else {
                if (avg) for (i = 0; i < w; i++) dst[i] = (u8)((dst[i] + ((s[i] + s[i + 1] + s2[i] + s2[i + 1] + 2) >> 2) + 1) >> 1);
                else for (i = 0; i < w; i++) dst[i] = (u8)((s[i] + s[i + 1] + s2[i] + s2[i + 1] + 2) >> 2);
            }
        }
    }
}

/* a prediction for the macroblock at (bx, by) from frame `ref`: the whole frame, or one field of the destination
   (dfield 0 top, 1 bottom) from field sfield of the reference */
static void predict_one(int ref, int bx, int by, int field, int sfield, int dfield, int dx, int dy, int avg)
{
    u8 **s = M.plane[ref], **d = M.plane[M.cur];
    int st = M.stride, cst = M.cstride;
    if (!field) {
        mc(s[0], st, M.w, M.h, d[0] + by * st + bx, st, 16, 16, bx, by, dx, dy, avg);
        dx /= 2;
        dy /= 2;
        mc(s[1], cst, M.w / 2, M.h / 2, d[1] + (by / 2) * cst + bx / 2, cst, 8, 8, bx / 2, by / 2, dx, dy, avg);
        mc(s[2], cst, M.w / 2, M.h / 2, d[2] + (by / 2) * cst + bx / 2, cst, 8, 8, bx / 2, by / 2, dx, dy, avg);
    } else {
        int fy = by >> 1;
        mc(s[0] + (sfield ? st : 0), st * 2, M.w, M.h / 2, d[0] + (dfield ? st : 0) + fy * st * 2 + bx, st * 2, 16, 8, bx,
           fy, dx, dy, avg);
        dx /= 2;
        dy /= 2;
        mc(s[1] + (sfield ? cst : 0), cst * 2, M.w / 2, M.h / 4, d[1] + (dfield ? cst : 0) + (fy / 2) * cst * 2 + bx / 2,
           cst * 2, 8, 4, bx / 2, fy / 2, dx, dy, avg);
        mc(s[2] + (sfield ? cst : 0), cst * 2, M.w / 2, M.h / 4, d[2] + (dfield ? cst : 0) + (fy / 2) * cst * 2 + bx / 2,
           cst * 2, 8, 4, bx / 2, fy / 2, dx, dy, avg);
    }
}

static void predict(int bx, int by, int type, int motion)
{
    int avg = 0;
    if ((type & MB_FWD) || M.type == PIC_P) {
        int ref = M.type == PIC_B ? M.ref_old : M.ref_old;
        if (motion == MC_FIELD && (type & MB_FWD)) {
            predict_one(ref, bx, by, 1, M.fsel[0][0], 0, M.pmv[0][0][0], M.pmv[0][0][1] >> 1, 0);
            predict_one(ref, bx, by, 1, M.fsel[1][0], 1, M.pmv[1][0][0], M.pmv[1][0][1] >> 1, 0);
        } else {
            predict_one(ref, bx, by, 0, 0, 0, M.pmv[0][0][0], M.pmv[0][0][1], 0);
        }
        avg = 1;
    }
    if (type & MB_BWD) {
        int ref = M.ref_new;
        if (motion == MC_FIELD) {
            predict_one(ref, bx, by, 1, M.fsel[0][1], 0, M.pmv[0][1][0], M.pmv[0][1][1] >> 1, avg);
            predict_one(ref, bx, by, 1, M.fsel[1][1], 1, M.pmv[1][1][0], M.pmv[1][1][1] >> 1, avg);
        } else {
            predict_one(ref, bx, by, 0, 0, 0, M.pmv[0][1][0], M.pmv[0][1][1], avg);
        }
    }
}

/* ---------------------------------------------------------------- motion vectors (7.6.3) */

static int motion_code(br *b)
{
    u32 e = T.mvc[show(b, 10)];
    int v;
    if (!e)
        return 0;
    skip(b, (int)(e >> 24));
    v = (int)(e & 0xff) - 1;
    if (v && get1(b))
        v = -v;
    return v;
}

static void vector_component(br *b, int *pred, int fcode)
{
    int r = fcode - 1, lim = 16 << r, code = motion_code(b), res = 0, v = *pred;
    if (r > 0 && code)
        res = (int)get(b, r);
    if (code > 0) {
        v += ((code - 1) << r) + res + 1;
        if (v >= lim)
            v -= lim + lim;
    } else if (code < 0) {
        v -= ((-code - 1) << r) + res + 1;
        if (v < -lim)
            v += lim + lim;
    }
    *pred = v;
}

static void motion_vectors(br *b, int s, int motion)
{
    if (motion == MC_FIELD) {
        int r;
        for (r = 0; r < 2; r++) {
            M.fsel[r][s] = (int)get1(b);
            vector_component(b, &M.pmv[r][s][0], M.f[s][0]);
            M.pmv[r][s][1] >>= 1;
            vector_component(b, &M.pmv[r][s][1], M.f[s][1]);
            M.pmv[r][s][1] <<= 1;
        }
    } else {
        vector_component(b, &M.pmv[0][s][0], M.f[s][0]);
        vector_component(b, &M.pmv[0][s][1], M.f[s][1]);
        M.pmv[1][s][0] = M.pmv[0][s][0];
        M.pmv[1][s][1] = M.pmv[0][s][1];
    }
}

static void reset_pmv(void)
{
    int r, s;
    for (r = 0; r < 2; r++)
        for (s = 0; s < 2; s++)
            M.pmv[r][s][0] = M.pmv[r][s][1] = 0;
}

static void reset_dc(void) { M.dc_pred[0] = M.dc_pred[1] = M.dc_pred[2] = 1 << (M.dc_prec + 7); }

/* ---------------------------------------------------------------- macroblocks and slices (6.2.4, 6.2.5) */

static void skipped(int mba)
{
    int bx = (mba % M.mbw) * 16, by = (mba / M.mbw) * 16;
    reset_dc();
    if (M.type == PIC_P) {
        reset_pmv();
        predict(bx, by, MB_FWD, MC_FRAME);
    } else if (M.type == PIC_B) {
        predict(bx, by, M.last_type & (MB_FWD | MB_BWD), MC_FRAME);
    }
}

static int macroblock(br *b, int mba)
{
    int bx = (mba % M.mbw) * 16, by = (mba / M.mbw) * 16, type, motion = MC_FRAME, dct_field = 0, cbp, i;
    u32 e = M.type == PIC_I ? T.mbi[show(b, 2)] : M.type == PIC_P ? T.mbp[show(b, 6)] : T.mbb[show(b, 6)];
    if (!e)
        return 0;
    skip(b, (int)(e >> 24));
    type = (int)(e & 0xff);
    if (type & (MB_FWD | MB_BWD)) {
        if (!M.fpfd)
            motion = (int)get(b, 2);
    }
    if (!M.fpfd && (type & (MB_INTRA | MB_PATTERN)))
        dct_field = (int)get1(b);
    if (type & MB_QUANT)
        M.qscale = qscale_of(get(b, 5));
    if (motion == MC_DMV || motion == 0) {
        if (!M.warned++)
            dw2_log("mpeg2: a prediction type this decoder does not have (dual prime)", 0);
        return 0;
    }
    if ((type & MB_FWD) || ((type & MB_INTRA) && M.conceal))
        motion_vectors(b, 0, (type & MB_INTRA) ? MC_FRAME : motion);
    if (type & MB_BWD)
        motion_vectors(b, 1, motion);
    if ((type & MB_INTRA) && M.conceal)
        skip(b, 1);
    if (type & MB_PATTERN) {
        e = T.cbp[show(b, 9)];
        if (!e)
            return 0;
        skip(b, (int)(e >> 24));
        cbp = (int)(e & 0xff) - 1;
    } else {
        cbp = (type & MB_INTRA) ? 63 : 0;
    }
    if (type & MB_INTRA) {
        if (!M.conceal)
            reset_pmv();
    } else {
        reset_dc();
        if (M.type == PIC_P && !(type & MB_FWD)) {
            reset_pmv();
            motion = MC_FRAME;
        }
        predict(bx, by, type, motion);
    }
    for (i = 0; i < 6; i++) {
        u8 *dst;
        int stride;
        if (!(cbp & (32 >> i)))
            continue;
        if (!block_coeffs(b, type & MB_INTRA, i < 4 ? 0 : i - 3))
            return 0;
        idct(M.block);
        if (i < 4) {
            if (dct_field) {
                dst = M.plane[M.cur][0] + (by + (i >> 1)) * M.stride + bx + (i & 1) * 8;
                stride = M.stride * 2;
            } else {
                dst = M.plane[M.cur][0] + (by + (i >> 1) * 8) * M.stride + bx + (i & 1) * 8;
                stride = M.stride;
            }
        } else {
            dst = M.plane[M.cur][i - 3] + (by / 2) * M.cstride + bx / 2;
            stride = M.cstride;
        }
        if (type & MB_INTRA)
            block_put(dst, stride);
        else
            block_add(dst, stride);
    }
    M.last_type = type;
    return 1;
}

static void slice(br *b, int row)
{
    int mba = row * M.mbw - 1, total = M.mbw * M.mbh, first = 1;
    if (row >= M.mbh)
        return;
    M.qscale = qscale_of(get(b, 5));
    if (get1(b)) {                         /* intra_slice_flag: intra_slice, reserved bits, extra information */
        skip(b, 8);
        while (get1(b))
            skip(b, 8);
    }
    reset_dc();
    reset_pmv();
    M.last_type = 0;
    for (;;) {
        int inc = 0, k;
        for (;;) {
            u32 e = T.mba[show(b, 11)];
            int v;
            if (!e)
                return;
            skip(b, (int)(e >> 24));
            v = (int)(e & 0xff);
            if (v == 34) { inc += 33; continue; }
            if (v == 35) continue;
            inc += v;
            break;
        }
        if (first) {
            mba += inc;
            first = 0;
        } else {
            for (k = 1; k < inc; k++) {
                if (++mba >= total)
                    return;
                skipped(mba);
            }
            mba++;
        }
        if (mba >= total)
            return;
        if (!macroblock(b, mba))
            return;                        /* the rest of the slice is lost: the next start code is the next slice */
        if (b->pos + 23 >= b->end || show(b, 23) == 0)
            return;
    }
}

/* ---------------------------------------------------------------- headers (6.2.2, 6.2.3) */

static void sequence_header(br *b)
{
    int w = (int)get(b, 12), h = (int)get(b, 12), i;
    skip(b, 4);                            /* aspect ratio */
    M.rate = (int)get(b, 4);
    skip(b, 18 + 1 + 10 + 1);              /* bit rate, marker, VBV size, constrained parameters */
    if (get1(b))
        for (i = 0; i < 64; i++) M.intra_q[zigzag[i]] = (u8)get(b, 8);
    else
        for (i = 0; i < 64; i++) M.intra_q[i] = default_intra[i];
    if (get1(b))
        for (i = 0; i < 64; i++) M.inter_q[zigzag[i]] = (u8)get(b, 8);
    else
        for (i = 0; i < 64; i++) M.inter_q[i] = 16;
    if (w <= 0 || h <= 0 || w > 1920 || h > 1152)
        return;
    if (!M.have_seq || M.disp_w != w || M.disp_h != h) {
        int p, k;
        M.disp_w = w;
        M.disp_h = h;
        M.mbw = (w + 15) / 16;
        M.mbh = 2 * ((h + 31) / 32);       /* interlaced sequences: a whole number of field macroblock rows */
        M.w = M.mbw * 16;
        M.h = M.mbh * 16;
        M.stride = M.w;
        M.cstride = M.w / 2;
        for (p = 0; p < 3; p++)
            for (k = 0; k < 3; k++) {
                unsigned int n = (unsigned int)(k ? (M.w / 2) * (M.h / 2) : M.w * M.h), j;
                M.plane[p][k] = dw2_big_alloc(n + 64);
                for (j = 0; j < n; j++)
                    M.plane[p][k][j] = (u8)(k ? 128 : 16);
            }
        M.ref_old = 0;
        M.ref_new = 1;
        M.refs = 0;
        M.held = 0;
    }
    M.have_seq = 1;
}

static void extension(br *b)
{
    int id = (int)get(b, 4), i;
    if (id == 1) {                         /* sequence extension */
        M.mpeg2 = 1;
    } else if (id == 3) {                  /* quant matrix extension */
        if (get1(b))
            for (i = 0; i < 64; i++) M.intra_q[zigzag[i]] = (u8)get(b, 8);
        if (get1(b))
            for (i = 0; i < 64; i++) M.inter_q[zigzag[i]] = (u8)get(b, 8);
    } else if (id == 8) {                  /* picture coding extension */
        M.f[0][0] = (int)get(b, 4); M.f[0][1] = (int)get(b, 4);
        M.f[1][0] = (int)get(b, 4); M.f[1][1] = (int)get(b, 4);
        M.dc_prec = (int)get(b, 2);
        M.structure = (int)get(b, 2);
        skip(b, 1);                        /* top_field_first */
        M.fpfd = (int)get1(b);
        M.conceal = (int)get1(b);
        M.qtype = (int)get1(b);
        M.ivlc = (int)get1(b);
        M.alt = (int)get1(b);
        M.pic_ok = M.structure == 3 && M.have_seq;
        if (M.structure != 3 && !M.warned++)
            dw2_log("mpeg2: field pictures are not decoded", 0);
    }
}

static void show_frame(int slot)
{
    if (M.out)
        M.out(M.plane[slot][0], M.plane[slot][1], M.plane[slot][2], M.disp_w, M.disp_h, M.stride, M.out_ctx);
    M.frames_out++;
}

/* a picture is complete: B pictures are shown at once, a reference picture when the next one arrives */
static void picture_end(void)
{
    if (!M.pic_open)
        return;
    M.pic_open = 0;
    if (M.type == PIC_B)
        show_frame(M.cur);
}

static void picture_header(br *b)
{
    picture_end();
    skip(b, 10);                           /* temporal reference */
    M.type = (int)get(b, 3);
    skip(b, 16);                           /* VBV delay */
    M.pic_ok = 0;                          /* until its coding extension (MPEG-1 streams are not decoded) */
    if (M.type < PIC_I || M.type > PIC_B || !M.have_seq)
        return;
    if (M.type == PIC_B) {
        if (M.refs < 2) {                  /* B pictures before both references (an open group after a seek) */
            M.type = 0;
            return;
        }
        M.cur = 3 - M.ref_old - M.ref_new;
    } else {
        int t;
        if (M.held)
            show_frame(M.ref_new);         /* the reference before this one, now due */
        t = M.ref_old;
        M.ref_old = M.ref_new;
        M.ref_new = t;
        M.cur = M.ref_new;
        M.held = 1;
        if (M.refs < 2)
            M.refs++;
    }
    M.pic_open = 1;
}

/* ---------------------------------------------------------------- the interface */

void dw2_mpeg_reset(void)
{
    tables();
    picture_end();
    M.refs = 0;
    M.held = 0;
    M.pic_open = 0;
    M.pic_ok = 0;
    M.type = 0;
}

/* the frame that is still held when the stream ends */
void dw2_mpeg_flush(dw2_mpeg_out out, void *ctx)
{
    M.out = out;
    M.out_ctx = ctx;
    picture_end();
    if (M.held)
        show_frame(M.ref_new);
    M.held = 0;
}

/* n bytes of the video elementary stream holding whole headers and pictures, followed by at least 8 bytes of
   padding; every frame that becomes due goes to out. Returns the number of frames given out. */
int dw2_mpeg_decode(const u8 *d, unsigned int n, dw2_mpeg_out out, void *ctx)
{
    unsigned int i = 0;
    int before;
    tables();
    M.out = out;
    M.out_ctx = ctx;
    before = M.frames_out;
    while (i + 4 <= n) {
        br b;
        int code;
        if (d[i] || d[i + 1] || d[i + 2] != 1) {
            i++;
            continue;
        }
        code = d[i + 3];
        b.d = d;
        b.pos = (i + 4) * 8;
        b.end = n * 8;
        if (code == 0xb3)
            sequence_header(&b);
        else if (code == 0xb5)
            extension(&b);
        else if (code == 0x00)
            picture_header(&b);
        else if (code >= 1 && code <= 0xaf) {
            if (M.pic_open && M.pic_ok && M.type)
                slice(&b, code - 1);
        }
        i += 4;
    }
    picture_end();
    return M.frames_out - before;
}

void dw2_mpeg_size(int *w, int *h) { *w = M.disp_w; *h = M.disp_h; }
int dw2_mpeg_rate_code(void) { return M.rate; }
