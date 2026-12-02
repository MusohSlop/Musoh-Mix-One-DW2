#include "frame_parity.h"
/* US-only (SLUS_200.79 0x291480): the continue screen: ask to save, write the continue save with
   continue_main and show its progress, then the result message and the return to the game. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
extern int continue_process;
extern int continue_sno;
extern int continue_count;
extern int continue_per;
extern struct {
    unsigned char pad[0x3e88];
    int w3e88;
    unsigned char pad2[5];
    unsigned char b3e91;
    unsigned char pad3[6];
    int w3e98;
} maindata;
extern int gBGM_Num[][2];
extern int kSndWrapBGMstop(void);
extern void kSndWrapBGMplay(int, int);
extern void save_comalgo(void);
extern void MCardInitGame2048(int, int, int);
extern void OptionMCardEnd(int, int);
extern void KWindowBCol(int);
extern int KPutsSeatXYWHT(int, int, int, int, int);
extern void KPutsSeatFlagChg(int, int);
extern void KPutsPlconClear(int);
extern void KPrintf(char *, const char *, ...);
extern int continue_main(void);
#if DW2_REGION >= DW2_REGION_EU
/* EU: the BGM fades out over 8 frames before the save prompt is answered (case 10). */
extern int MCARD_GameVol;
extern int MCARD_VolCounter;
extern int NowBgmVolumGet(void);
extern int kSndWrapBGMvolume(int);
extern int Kajyuu(int, int, int, int);
#define CONT_SEAT_Y 46
#define CONT_WIN_Y 54
#else
#define CONT_SEAT_Y 40
#define CONT_WIN_Y 48
#endif
/* Defined after control_cont_proc: the original puts this string 8 bytes before the 16-aligned jump
   table (the bytes before it are MCardInitGame2048's table in the whole TU). */
#if DW2_REGION >= DW2_REGION_FR /* France, Germany: 12x16 continue text */
#define CONT_MOJI_SIZE 12
#define CONT_MOJI_PITCH 16
#else
#define CONT_MOJI_SIZE 14
#define CONT_MOJI_PITCH 20
#endif
#if DW2_REGION == DW2_REGION_FR
#define SAVE_MSG_LEN 14
#elif DW2_REGION == DW2_REGION_DE
#define SAVE_MSG_LEN 23
#else
#define SAVE_MSG_LEN 15
#endif
static const char save_msg[SAVE_MSG_LEN];

int control_cont_proc(void)
{
    char buf[16];
    unsigned int result;
    int per;
    int max;

    switch (continue_process) {
    case 0:
        break;
    case 1:
        InpYnReset();
        InpYN2Wait(save_msg, 200, 200, 1);
#if DW2_REGION >= DW2_REGION_EU
        MCARD_GameVol = NowBgmVolumGet();
        continue_process = 10;
        MCARD_VolCounter = 0;
        break;
    case 10:
        if (MCARD_VolCounter >= 8) {
            kSndWrapBGMstop();
            kSndWrapBGMvolume(NowBgmVolumGet());
            continue_process = 2;
        } else {
            kSndWrapBGMvolume(Kajyuu(MCARD_GameVol, 7 - MCARD_VolCounter, 0, MCARD_VolCounter));
            MCARD_VolCounter++;
        }
#else
        kSndWrapBGMstop();
        continue_process = 2;
#endif
        break;
    case 2:
        switch (InpYNRet()) {
        case 1:
            InpYNClose();
            save_comalgo();
            MCardInitGame2048(DW2_FRAME_PARITY, 6, maindata.w3e88);
            KWindowBCol(0);
            continue_sno = KPutsSeatXYWHT(16, CONT_SEAT_Y, 608, 132, 0);
            KWindowBCol(0);
            Mc2Data.language = 0;
            Mc2Data.moji_size = CONT_MOJI_SIZE;
            Mc2Data.moji_pitch = CONT_MOJI_PITCH;
            Mc2Data.win_x = 32;
            Mc2Data.win_y = CONT_WIN_Y;
            Mc2Data.win_w = 576;
            Mc2Data.win_h = 50;
            Mc2Data.inputx = 200;
            Mc2Data.inputy = 200;
            continue_process = 3;
            break;
        case 2:
            InpYnReset();
            goto restart;
        }
        break;
    case 3:
        result = continue_main();
        switch (result) {
        case 0:
            KPutsPlconClear(continue_per);
            KPutsStandard();
            KWindowSize(160, 32);
            KWindowPos(272, 144);
            KWindowMojiSize(16, 28);
            max = 284;
            per = Mc2Data.us_extra[1] * 2 < max ? Mc2Data.us_extra[1] * 2 : max;
            KPrintf(buf, "%3d%%", per * 100 / max);
            continue_per = KPuts(buf);
            break;
        case 1:
            KPutsPlconClear(continue_per);
            continue_per = 128;
            InpYNClose();
            continue_process = 5;
            continue_count = 0;
            break;
        case 2:
            KPutsPlconClear(continue_per);
            continue_per = 128;
            InpYNClose();
            continue_process = 4;
            continue_count = 0;
            break;
        }
        break;
    case 4:
        if (continue_count < 120) {
            continue_count++;
        } else {
            OptionMCardEnd(DW2_FRAME_PARITY, 6);
            InpYnReset();
            if (Mc2Data.handle != -1) {
                sceMcClose(Mc2Data.handle);
                sceMcSync(0, &Mc2Data.command, &Mc2Data.result);
                Mc2Data.handle = -1;
            }
            if (Mc2Data.work) {
                free(Mc2Data.work);
                Mc2Data.work = 0;
            }
            if ((unsigned int)Mc2Data.msg_text < 128) {
                KPutsFade(Mc2Data.msg_text, 1, 16);
                KPutsPlAnimeSet(Mc2Data.msg_text, 3, 16);
                Mc2Data.msg_prev = 26;
                Mc2Data.message = 0;
                Mc2Data.msg_text = 128;
            }
            if ((unsigned int)Mc2Data.msg_text2 < 128) {
                KPutsFade(Mc2Data.msg_text2, 1, 16);
                KPutsPlAnimeSet(Mc2Data.msg_text2, 3, 16);
                Mc2Data.msg_prev2 = 26;
                Mc2Data.message2 = 26;
                Mc2Data.msg_text2 = 128;
            }
            KPutsSeatFlagChg(continue_sno, 0);
            continue_process = 1;
            continue_sno = 4;
            continue_count = 0;
        }
        break;
    case 5:
        if (continue_count < 120) {
            continue_count++;
        } else {
            KPutsPlconClear(continue_per);
            continue_per = 128;
            OptionMCardEnd(DW2_FRAME_PARITY, 6);
            InpYnReset();
            if (Mc2Data.handle != -1) {
                sceMcClose(Mc2Data.handle);
                sceMcSync(0, &Mc2Data.command, &Mc2Data.result);
                Mc2Data.handle = -1;
            }
            if (Mc2Data.work) {
                free(Mc2Data.work);
                Mc2Data.work = 0;
            }
            if ((unsigned int)Mc2Data.msg_text < 128) {
                KPutsFade(Mc2Data.msg_text, 1, 16);
                KPutsPlAnimeSet(Mc2Data.msg_text, 3, 16);
                Mc2Data.msg_prev = 26;
                Mc2Data.message = 0;
                Mc2Data.msg_text = 128;
            }
            if ((unsigned int)Mc2Data.msg_text2 < 128) {
                KPutsFade(Mc2Data.msg_text2, 1, 16);
                KPutsPlAnimeSet(Mc2Data.msg_text2, 3, 16);
                Mc2Data.msg_prev2 = 26;
                Mc2Data.message2 = 26;
                Mc2Data.msg_text2 = 128;
            }
            KPutsSeatFlagChg(continue_sno, 0);
        restart:
            continue_sno = 4;
            continue_process = 0;
            continue_count = 0;
            kSndWrapBGMplay(gBGM_Num[maindata.b3e91][maindata.w3e98], -1);
            return 1;
        }
        break;
    }
    InpYNVifTrans(DW2_FRAME_PARITY);
    return 0;
}

#if DW2_REGION == DW2_REGION_FR
static const char save_msg[SAVE_MSG_LEN] = "Enregistrer ?";
#elif DW2_REGION == DW2_REGION_DE
static const char save_msg[SAVE_MSG_LEN] = "M}chten Sie speichern?"; /* '}' is o-umlaut in the font */
#else
static const char save_msg[SAVE_MSG_LEN] = "Will you Save?";
#endif
#endif
