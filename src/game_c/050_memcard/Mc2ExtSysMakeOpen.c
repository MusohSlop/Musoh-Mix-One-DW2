#include "050_memcard.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"
#endif

int Mc2ExtSysMakeOpen(int step)
{
    /* icon.sys colours and lights (bgcolor.243, lightdir.244, lightcol.245, ambient.246) */
    static MC_BG bgcolor = {{0, 0, 0x0000001300000065ULL, 0, 0, 0, 0x0000001900000078ULL, 0}};
    static MC_LIGHT lightdir = {{0x3ed095d1be7eca25ULL, 0x000000003eac853cULL,
                                 0xbee3fe5dbe957de1ULL, 0x000000003d9fc548ULL, 0, 0}};
    static MC_LIGHT lightcol = {{0x3e8000003eb33333ULL, 0x000000003e4ccccdULL,
                                 0x3e4ccccd3e19999aULL, 0x000000003e99999aULL, 0, 0}};
    static MC_AMBIENT ambient = {{0x3e99999a3e99999aULL, 0x000000003e99999aULL}};
    int result = 0;
    int i;
    MC2DATA *card;
    switch (step) {
    case 0:
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        memset(&icon_sys, 0, DW2_CARD_ICON_SYS_BYTES);
        memcpy(icon_sys.head, "PS2D", sizeof icon_sys.head);
#else
        memset(&icon_sys, 964, 0);
        strcpy(icon_sys.head, "PS2D");
#endif
#if DW2_REGION >= DW2_REGION_US
        /* "DYNASTY WARRIORS2", full-width Shift-JIS */
        sprintf(icon_sys.title, "\x82\x63\x82\x78\x82\x6d\x82\x60\x82\x72\x82\x73\x82\x78\x81\x40\x82\x76\x82\x60\x82\x71\x82\x71\x82\x68\x82\x6e\x82\x71\x82\x72\x82\x51");
#else
        sprintf(icon_sys.title, "\x90\x5e\x81\x45\x8e\x4f\x8d\x91\x96\xb3\x91\x6f\x81\x69\x83\x5a\x81\x5b\x83\x75\x83\x66\x81\x5b\x83\x5e\x81\x6a");
#endif
#if DW2_REGION >= DW2_REGION_US
        icon_sys.line = 32;
#else
        icon_sys.line = 12;
#endif
        icon_sys.transparent = 0x70;
        memcpy(&icon_sys.bgcolor, &bgcolor, sizeof(bgcolor));
        memcpy(&icon_sys.lightdir, &lightdir, sizeof(lightdir));
        memcpy(&icon_sys.lightcol, &lightcol, sizeof(lightcol));
        memcpy(&icon_sys.ambient, &ambient, sizeof(ambient));
        strcpy(icon_sys.view, iconname_cr);
        strcpy(icon_sys.copy, iconname_cr);
        strcpy(icon_sys.remove, iconname_cr);
        Mc2Data.pending = 0;
        Mc2Data.command = 0;
        Mc2Data.result = -10;
#if DW2_REGION >= DW2_REGION_US
        Mc2Data.us_extra[1] = 0;
#endif
        i = 0;
        do {
            i++;
            result = sceMcOpen(Mc2Data.port, Mc2Data.slot, sysname, 514);
            if (!result) break;
        } while (i < 2);
        if (result) {
            Mc2Data.state += 2;
            Mc2Data.result = -11;
        } else {
            Mc2Data.state++;
        }
        break;
    case 1:
        if (SyncMemoryCard() == 1) {
            if (PlainResult() < 0 && Mc2Data.retries < 2) {
                Mc2Data.retries++;
                Mc2Data.state--;
            } else {
                card = &Mc2Data;
                card->retries = 0;
                Mc2Data.state++;
                if (CardResult(card) >= 0) {
                    Mc2Data.handle = HandleResult();
                } else {
                    Mc2Data.handle = -1;
                }
            }
        }
        break;
    case 2:
        break;
    }
    return result;
}
