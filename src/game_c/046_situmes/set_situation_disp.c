#include "046_situmes.h"
extern int gGameMode;
extern int KPutsR2LChk(int);
extern int set_message(int line);
extern void KWindowSetCentering(int);
extern void set_situation_minimap(int, SituPoint *);
extern void KPutsSeatCaution(int, int);
extern void KPutsClearL2L(int);

void set_situation_disp(void)
{
    if ((gGameMode & 0xf2) == 0
        || ((unsigned int)((unsigned short)situation_data.id[0] - 263) < 2 && (gGameMode & 0x12) == 0x12)) {
        if (situation_data.event == 0) {
            if (situation_data.state) {
                if (KPutsR2LChk(situation_data.interval) == 1) {
                    if (situation_data.show > 0) {
                        situation_data.show--;
                    } else if (situation_data.count) {
                        situation_data.interval = set_message(situation_data.interval);
                        KWindowSetCentering(0);
                    } else {
                        set_situation_minimap(0, 0);
                        KPutsSeatCaution(0, 0);
                        KPutsClearL2L(situation_data.interval);
                    }
                } else if (KPutsR2LChk(situation_data.interval) == 0) {
                    situation_data.state = 0;
                }
            } else if (situation_data.count) {
                situation_data.state = 1;
                situation_data.interval = SITU_NO_WINDOW;
                situation_data.interval = set_message(SITU_NO_TEXT);
                KWindowSetCentering(0);
            } else {
                set_situation_minimap(0, 0);
            }
        }
    }
}
