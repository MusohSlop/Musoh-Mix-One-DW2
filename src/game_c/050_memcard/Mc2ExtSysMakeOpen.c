#include "050_memcard.h"

int Mc2ExtSysMakeOpen(int step)
{
    int result = 0;
    int i;
    MC2DATA *card;
    switch (step) {
    case 0:
        memset(&icon_sys, 964, 0);
        strcpy(icon_sys.head, "PS2D");
        sprintf(icon_sys.title, "\x90\x5e\x81\x45\x8e\x4f\x8d\x91\x96\xb3\x91\x6f\x81\x69\x83\x5a\x81\x5b\x83\x75\x83\x66\x81\x5b\x83\x5e\x81\x6a");
        icon_sys.transparent = 0x70;
        icon_sys.line = 12;
        icon_sys.bgcolor = icon_bg;
        icon_sys.lightdir = icon_dir;
        icon_sys.lightcol = icon_light;
        icon_sys.ambient = icon_ambient;
        strcpy(icon_sys.view, iconname_cr);
        strcpy(icon_sys.copy, iconname_cr);
        strcpy(icon_sys.remove, iconname_cr);
        Mc2Data.pending = 0;
        Mc2Data.command = 0;
        Mc2Data.result = -10;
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
                    Mc2Data.handle = PlainResult();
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
