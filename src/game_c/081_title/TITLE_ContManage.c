#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define FR(n) ((n) * 5 / 6)
#elif DW2_REGION >= DW2_REGION_US
#define FR(n) (n)
#else
#define FR(n) (n)
#endif
#if DW2_REGION >= DW2_REGION_US
#include "081_title.h"
/* US: which = 2 (first continue menu), 3 (second crystal set) or 4 (Free Mode); Cross decides,
 * Circle backs out; leaves with step 5 (TITLE_STEP_FINISHED) or 3 (on to the second menu). */
int TITLE_ContManage(int *mode, int which)
{
    int result = which;
    if (which == 3) {
        TitleCrystalSelect = 1; TitleCrystalTimer = 0; TITLE_CrystalInOut(2, 1, 0);
    } else {
        TitleCrystalSelect = 1; TitleCrystalTimer = 0; TITLE_CrystalInOut(1, 1, 0);
    }
    while (1) {
        if (TitleWorldTimer > FR(900)) { result = 5; break; }
        if (pad_data) {
            TitleWorldTimer = 0;
            if (pad_tr & 0x4000) {
                msSeOnMenu(2, 112);
                switch (which) {
                case 2:
                    if (!TitleCrystalSelect) { result = 5; *mode = 4; }
                    else if (gstatus2.musou_saved) result = 3;
                    else { result = 5; *mode = 5; }
                    break;
                case 3:
                    result = 5; if (!TitleCrystalSelect) *mode = 5;
                    else *mode = 6;
                    break;
                case 4:
                    result = 5; if (!TitleCrystalSelect) *mode = 7;
                    else *mode = 8;
                    break;
                }
                break;
            }
            if (pad_tr & 0x2000) { result = 1; msSeOnMenu(4, 112); break; }
            if (pad_tr & 0x80) {
                if (which == 3) {
                    if (TitleCrystalSelect != 0) { msSeOnMenu(0, 112); TitleCrystalSelect = 0; TitleCrystalTimer = 0; }
                } else {
                    if (TitleCrystalSelect != 0) { msSeOnMenu(0, 112); TitleCrystalSelect = 0; TitleCrystalTimer = 0; }
                }
            } else if (pad_tr & 0x20) {
                if (which == 3) {
                    if (TitleCrystalSelect != 1) { msSeOnMenu(0, 112); TitleCrystalSelect = 1; TitleCrystalTimer = 0; }
                } else {
                    if (TitleCrystalSelect != 1) { msSeOnMenu(0, 112); TitleCrystalSelect = 1; TitleCrystalTimer = 0; }
                }
            }
        }
        TITLE_VSync();
        TitleWorldTimer++;
    }
    if (result != 5) {
        if (which == 3) TITLE_CrystalInOut(2, 0, 0);
        else if (result == 3) TITLE_CrystalInOut(1, 0, 1);  /* on to the second menu: flipped ring */
        else TITLE_CrystalInOut(1, 0, 0);
        if (result == 1) { TitleCrystalSelect = 0; TitleCrystalTimer = 0; }
    } else if (*mode != 3) {
        if (which == 3) TITLE_CrystalDecide(1); else TITLE_CrystalDecide(2);
    }
    return result;
}
#else
/* FAKEMATCH: not a device; main_callback ISR writes pad_data/pad_tr at 0x201030/0x20103c (volatile kept from the JP body), tagged for the gate. */
typedef unsigned long long u64;extern volatile u64 pad_data,pad_tr;extern int TitleCrystalSelect,TitleCrystalTimer,TitleWorldTimer;extern void TITLE_CrystalInOut(int,int),TITLE_CrystalDecide(int),TITLE_VSync(void),msSeOnMenu(int,int);
int TITLE_ContManage(int*mode){int result;TitleCrystalSelect=1;TitleCrystalTimer=0;TITLE_CrystalInOut(1,1);while(1){if(TitleWorldTimer>900){result=3;break;}if(pad_data){TitleWorldTimer=0;if(pad_tr&0x2000){msSeOnMenu(2,112);if(!TitleCrystalSelect){*mode=4;result=3;break;}*mode=5;result=3;break;}if(pad_tr&0x4000){result=1;msSeOnMenu(4,112);break;}if(pad_tr&0x80){if(TitleCrystalSelect!=0){msSeOnMenu(0,112);TitleCrystalSelect=0;TitleCrystalTimer=0;}}else if(pad_tr&0x20){if(TitleCrystalSelect!=1){msSeOnMenu(0,112);TitleCrystalSelect=1;TitleCrystalTimer=0;}}}TITLE_VSync();TitleWorldTimer++;}if(result==1){TITLE_CrystalInOut(1,0);TitleCrystalSelect=0;TitleCrystalTimer=0;}else if(*mode!=3)TITLE_CrystalDecide(1);return result;}

#endif
