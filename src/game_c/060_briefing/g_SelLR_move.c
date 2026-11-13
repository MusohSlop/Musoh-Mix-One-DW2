/* briefing.c: g_SelLR_move */
typedef unsigned long long u64;

#define GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))

typedef struct SelGour {
    u64 tag;
    u64 rgbaq0;
    u64 xyz0;
    u64 rgbaq1;
    u64 xyz1;
    u64 rgbaq2;
    u64 xyz2;
    u64 rgbaq3;
    u64 xyz3;
    u64 pad;
} SelGour;

extern int selgifcnt;

void g_SelLR_move(SelGour *gour, int pos, int count, int mode)
{
    int i;
    int left, right, fade;

    for (i = 0; i < selgifcnt * 2; i++) {
        gour[i].rgbaq3 = GS_SET_RGBAQ(0, 0, 0, 0, 1);
        gour[i].rgbaq2 = GS_SET_RGBAQ(0, 0, 0, 0, 1);
        gour[i].rgbaq1 = GS_SET_RGBAQ(0, 0, 0, 0, 1);
        gour[i].rgbaq0 = GS_SET_RGBAQ(0, 0, 0, 0, 1);
    }
    if (mode == 1 || mode == 2) {
        if (pos != 0) {
            right = ((count - pos) << 7) / (count - 1);
            left = (pos << 7) / (count - 1);
            fade = left - 64;
            if (fade < 0)
                fade = 0;
            if (mode == 2)
                gour += selgifcnt;
            for (i = 0; i < selgifcnt; i++, gour++) {
                gour->rgbaq0 = GS_SET_RGBAQ(0xe0, 0xe0, 0xff, fade, 1);
                gour->rgbaq1 = GS_SET_RGBAQ(0xf0, 0xf0, 0xff, left, 1);
                gour->rgbaq2 = GS_SET_RGBAQ(0xff, 0xff, 0xff, right, 1);
                gour->rgbaq3 = GS_SET_RGBAQ(0xe0, 0xe0, 0xff, fade, 1);
            }
        }
    }
}
