#include "frame_parity.h"
#include "068_stgclear.h"
/* France and Germany: the save prompt is translated (the German text uses the font's } for o-umlaut)
   and in Germany sits lower. */
#if DW2_REGION == DW2_REGION_FR
#undef STG_SAVE_ASK
#define STG_SAVE_ASK "Enregistrer ?"
#define STG_SAVE_ASK_Y 316
#elif DW2_REGION == DW2_REGION_DE
#undef STG_SAVE_ASK
#define STG_SAVE_ASK "M}chten Sie speichern?"
#define STG_SAVE_ASK_Y 340
#else
#define STG_SAVE_ASK_Y 316
#endif
/* Europe: the stage-clear work areas (cl1buf, cl2buf, cl3buf) have a 256-byte text buffer
 * (64 in Japan and the US), so every member after it is 192 bytes further on. */
#if DW2_REGION >= DW2_REGION_EU
#define STG_TEXT_N 256
#else
#define STG_TEXT_N 64
#endif
/* Germany: the two mode buffers before the text are 1728 bytes each (1440 elsewhere), as in stgclear1_init. */
#if DW2_REGION == DW2_REGION_DE
#define STG_AFTER_TEXT(o) ((o) + STG_TEXT_N - 64 + 2 * (1728 - 1440))
#define STG_AFTER_MODES(o) ((o) + 2 * (1728 - 1440))
#else
#define STG_AFTER_TEXT(o) ((o) + STG_TEXT_N - 64)
#define STG_AFTER_MODES(o) (o)
#endif
typedef struct SCMainData {
    unsigned char pad0[0x3e88];
    int mcard;
    unsigned char pad3e8c[0x3e93 - 0x3e8c];
    unsigned char mode;
    int result;
} SCMainData;

extern SCMainData maindata;
extern char *stgclear_explain[];
extern unsigned char *cl0buf, *cl1buf, *cl2buf, *cl3buf;
extern void *stgclear_unit;
extern unsigned char gVif1Packet[];

extern void stgclear0_init(void), stgclear1_init(void), stgclear2_init(void), stgclear3_init(void);
extern void stgclear0_set(int), stgclear1_set(int), stgclear2_set(int);
extern void stgclear3_set(void);
extern void stgclear0_draw(void), stgclear1_draw(void), stgclear2_draw(void), stgclear3_draw(void);
extern void g_kPutsLoop(char *), g_kPutsLoopClear(void), KPutsVifTrans(void), kSndWrapFlush(int);
extern void fade_start(int, int, int);
extern int wait_vsync(void);
extern int fade_proc(void *, int);
extern void InpYnReset(void), InpYN2Wait(char *, int, int, int), InpYNVifTrans(int), InpYNClose(void);
extern int InpYNRet(void);
extern void MCardInitGame(int, int, int), MCardEndGame(int, int), MCardKPutsClearGame(void);
extern unsigned int MemoryCardProcessGame(int);
extern void KWindowBCol(int), KPutsSeatFlagChg(int, int);
extern int KPutsSeatXYWHT(int, int, int, int, int);
#if DW2_REGION >= DW2_REGION_US
extern void MusouMCardKPutsEria(int, int, int, int, int, int, int, int, int, int);
extern void kSndWrapBGMstop(void);
#if DW2_REGION >= DW2_REGION_EU
extern int NowBgmVolumGet(void), Kajyuu(int, int, int, int);
extern void kSndWrapBGMvolume(int);
#endif
#else
extern void MusouMCardKPutsEria(int, int, int, int, int, int, int, int, int);
#endif
extern int set_save_data(void);
extern void ClearDispUnitAll(void), free(void *), g_exit_font_moji(void *, int);

#define BUF (DW2_FRAME_PARITY)

#define stgclear_draw(m) \
    switch (m) { \
    case 0: stgclear0_set(1); stgclear0_draw(); break; \
    case 1: stgclear1_set(0); stgclear1_draw(); break; \
    case 2: stgclear2_set(0); stgclear2_draw(); break; \
    case 3: stgclear3_set(); stgclear3_draw(); break; \
    }

int StageClear(int mode)
{
    static int snum[3] = {4, 3, 5};
    unsigned int wait;
    int msg = 0;
#if DW2_REGION >= DW2_REGION_EU
    int step = 0; /* Europe fades the BGM out over 8 frames before the save question */
#endif
    int seat = 0;
#if DW2_REGION >= DW2_REGION_EU
    int faded = 0, volume = 0;
#endif
    int skip, end, fade, opened, asked, sno;
    unsigned int mc;
    int skip2;

    wait = 0;
    switch (mode) {
    case 0:
        stgclear0_init();
        msg = 0;
        break;
    case 1:
        stgclear1_init();
        msg = 3;
        break;
    case 2:
        stgclear2_init();
        msg = 4;
        break;
    case 3:
        stgclear3_init();
        if (maindata.result == STG_RESULT_EXPLAIN7)
            msg = 7;
        else
            msg = (maindata.mode == 4) ? 6 : 5;
        break;
    }
    skip = 0;
    g_kPutsLoop(stgclear_explain[msg]);
    fade_start(10, 0, 0);
    fade = 0;
    while (fade != 1) {
        stgclear_draw(mode);
        KPutsVifTrans();
        kSndWrapFlush(1);
        fade = fade_proc(gVif1Packet + BUF * 32, BUF);
        wait_vsync();
        if ((pad_data & 8) && (int)(pad_data & 1)) {
            skip = 1;
            break;
        }
    }
    end = skip;
    opened = 0;
    asked = 0;
    sno = snum[0];
    mc = 0;
    while (end == 0) {
        switch (mode) {
        case 0:
            stgclear0_set(1);
            stgclear0_draw();
            break;
        case 1:
            stgclear1_set(1);
            stgclear1_draw();
            break;
        case 2:
            stgclear2_set(1);
            stgclear2_draw();
            break;
        case 3:
            stgclear3_set();
            stgclear3_draw();
            break;
        case 4:
            stgclear3_set();
            stgclear3_draw();
            if (asked == 0) {
                asked = 1;
                InpYnReset();
#if DW2_REGION >= DW2_REGION_EU
                InpYN2Wait(STG_SAVE_ASK, 376, STG_SAVE_ASK_Y, 1);
                step = 0;
                faded = 0;
                volume = NowBgmVolumGet();
            } else if (faded == 0) {
                if (step >= 8) {
                    kSndWrapBGMstop();
                    faded = 1;
                    kSndWrapBGMvolume(NowBgmVolumGet());
                } else {
                    kSndWrapBGMvolume(Kajyuu(volume, 7 - step, 0, step));
                    step++;
                }
            }
#else
                InpYN2Wait(STG_SAVE_ASK, 376, 300, 1);
#if DW2_REGION >= DW2_REGION_US
                kSndWrapBGMstop();
#endif
            }
#endif
            InpYNVifTrans(BUF);
            break;
        case 5:
            stgclear3_set();
            stgclear3_draw();
            if (opened == 0) {
                opened = 1;
                MCardInitGame(BUF, sno, maindata.mcard);
                KWindowBCol(10);
#if DW2_REGION == DW2_REGION_FR
                seat = KPutsSeatXYWHT(360, 78, 276, 226, 0);
                KWindowBCol(0);
                MusouMCardKPutsEria(1, 1, 12, 12, 372, 78, 252, 113, 376, 316);
#elif DW2_REGION == DW2_REGION_DE
                seat = KPutsSeatXYWHT(360, 138, 276, 190, 0);
                KWindowBCol(0);
                MusouMCardKPutsEria(1, 1, 12, 12, 372, 138, 252, 95, 376, 340);
#elif DW2_REGION >= DW2_REGION_EU
                seat = KPutsSeatXYWHT(360, 134, 276, 170, 0);
                KWindowBCol(0);
                MusouMCardKPutsEria(1, 1, 14, 14, 372, 134, 252, 85, 376, 316);
#elif DW2_REGION >= DW2_REGION_US
                seat = KPutsSeatXYWHT(360, 110, 276, 178, 0);
                KWindowBCol(0);
                MusouMCardKPutsEria(1, 1, 14, 14, 372, 110, 252, 89, 376, 300);
#else
                seat = KPutsSeatXYWHT(360, 110, 276, 178, 0);
                KWindowBCol(0);
                MusouMCardKPutsEria(1, 1, 14, 372, 110, 252, 89, 376, 300);
#endif
            }
            mc = MemoryCardProcessGame(sno);
            InpYNVifTrans(BUF);
            break;
        case 6:
            stgclear3_set();
            stgclear3_draw();
            break;
        }
        KPutsVifTrans();
        kSndWrapFlush(1);
        wait_vsync();
        if ((unsigned)(mode - 4) >= 3 && (pad_data & 8)) {
            if (pad_data & 1)
                end = 1;
        }
        switch (mode) {
        default:
            if ((pad_tr & STG_PAD_NEXT) || (pad_tr & 8))
                end = 2;
            break;
        case 1:
            if ((pad_tr & STG_PAD_NEXT) || (pad_tr & 8)) {
                if (*(int *)(cl1buf + STG_AFTER_TEXT(0x125c)) != -1) {
                    *(int *)(cl1buf + STG_AFTER_TEXT(0x125c)) = 10;
                } else {
                    end = 2;
                    break;
                }
            }
            end = 0;
            break;
        case 2:
            if ((pad_tr & STG_PAD_NEXT) || (pad_tr & 8)) {
                if (*(int *)(cl2buf + STG_AFTER_TEXT(0x1b18)) != -1) {
                    *(int *)(cl2buf + STG_AFTER_TEXT(0x1b18)) = 10;
                } else {
                    end = 2;
                    break;
                }
            }
            end = 0;
            break;
        case 3:
            if ((pad_tr & STG_PAD_NEXT) || (pad_tr & 8)) {
                mode = 4;
                sno = snum[set_save_data() % 3];
            }
            break;
        case 4:
#if DW2_REGION >= DW2_REGION_EU
            if (faded == 0)
                break;
#endif
            switch (InpYNRet()) {
            case 1:
                mode = 5;
                InpYNClose();
                opened = 0;
                asked = 0;
                mc = 0;
                break;
            case 2:
                end = 2;
                InpYnReset();
                asked = 0;
                mode = 3;
                break;
            }
            break;
        case 5:
            switch (mc) {
            case 0:
            default:
                break;
#if DW2_REGION >= DW2_REGION_EU
            case 1:
                mode = 6;
                wait = 0;
                break;
            case 2:
                InpYnReset();
                mode = 6;
                wait = 0;
                break;
#else
            case 1:
            case 2:
                mode = 6;
                wait = 0;
                break;
#endif
            }
            break;
        case 6:
            if (++wait >= STG_CARD_WAIT) {
                switch (mc) {
                case 0:
                default:
                    break;
                case 1:
                    opened = 0;
                    MCardKPutsClearGame();
                    KPutsSeatFlagChg(seat, 0);
                    end = 2;
                    InpYnReset();
                    mode = 3;
                    MCardEndGame(BUF, sno);
                    break;
                case 2:
                    opened = 0;
                    MCardKPutsClearGame();
                    KPutsSeatFlagChg(seat, 0);
                    mode = 4;
                    InpYnReset();
                    MCardEndGame(BUF, sno);
                    break;
                }
            }
            break;
        }
    }
    skip2 = 0;
    fade_start(10, 0, 1);
    fade = 0;
    while (fade != 1) {
        stgclear_draw(mode);
        KPutsVifTrans();
        kSndWrapFlush(1);
        fade = fade_proc(gVif1Packet + BUF * 32, BUF);
        wait_vsync();
        if ((pad_data & 8) && (int)(pad_data & 1)) {
            skip2 = 1;
            break;
        }
    }
    end = skip2;
    kSndWrapFlush(1);
    wait_vsync();
    wait_vsync();
    g_kPutsLoopClear();
    switch (mode) {
    case 0:
#if DW2_REGION == DW2_REGION_FR
        g_exit_font_moji(cl0buf + 0x7820 + 0x120, 1);
#elif DW2_REGION == DW2_REGION_DE
        g_exit_font_moji(cl0buf + 0x7820 + 0x900, 1);
#else
        g_exit_font_moji(cl0buf + 0x7820, 1);
#endif
        free(cl0buf);
        cl0buf = 0;
        break;
    case 1:
        ClearDispUnitAll();
        free(stgclear_unit);
        stgclear_unit = 0;
        g_exit_font_moji(cl1buf + STG_AFTER_MODES(0xf60), 1);
        free(cl1buf);
        cl1buf = 0;
        break;
    case 2:
        ClearDispUnitAll();
        free(stgclear_unit);
        stgclear_unit = 0;
        g_exit_font_moji(cl2buf + STG_AFTER_MODES(0x1880), 1);
        free(cl2buf);
        cl2buf = 0;
        break;
    default:
        ClearDispUnitAll();
        free(stgclear_unit);
        stgclear_unit = 0;
        g_exit_font_moji(cl3buf + STG_AFTER_MODES(0xec0), 1);
        free(cl3buf);
        cl3buf = 0;
        break;
    }
    return end != 1;
}
