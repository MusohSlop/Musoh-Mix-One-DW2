#include "050_memcard.h"

enum {
    CARD_INFO_STEPS = 3,
    CARD_INFO_COMPLETE = 2,
    CARD_UNFORMATTED = -2,
    FILE_CACHE_COUNT = (int)(sizeof(Mc2Data.first) / sizeof(Mc2Data.first[0])),
    SAVE_CLUSTERS_REQUIRED = MC2_SAVE_CLUSTERS
};

enum {
    PROMPT_YES = 1,
    PROMPT_NO = 2,
    PROMPT_FADE_FRAMES = 16,
    PROMPT_TRANSITION_FRAMES = 18
};

static __inline__ void ResetCardCheck(void)
{
    int i;
    Mc2Data.state = 0;
    Mc2Data.add_directory = 0;
    for (i = 0; i < FILE_CACHE_COUNT; i++) {
        Mc2Data.first[i] = 0;
        Mc2Data.second[i] = 0;
    }
    Mc2Data.free_true = 0;
}

/* Mc2GetMcResult body, inlined with case 0 and case 2 as separate arms. */
static __inline__ int GameStartResult(void)
{
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        return -11;
    case 0:
        return Mc2Data.result;
    case 2:
        return Mc2Data.result;
    }
    return Mc2Data.result;
}

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "pc_save_text.h"
#define KAKUNIN_TEXT PCS_SPACE
#define KAKUNIN_PROMPT PCS_BEGIN
#if DW2_REGION >= DW2_REGION_EU
#define KAKUNIN_WIN_H 110
#define KAKUNIN_WIN_Y 116
#else
#define KAKUNIN_WIN_H 112
#define KAKUNIN_WIN_Y 124
#endif
#elif DW2_REGION == DW2_REGION_FR /* French: 0xb2 is e-acute in the font */
#define KAKUNIN_TEXT "M\262moire libre insuffisante sur la Memory Card (carte m\262moire) (8MB) (pour PlayStation 2). Dynasty Warriors II utilise %d Ko de m\262moire libre pour l'enregistrement."
#define KAKUNIN_PROMPT "Voulez-vous commencer ?"
#define KAKUNIN_WIN_H 110
#define KAKUNIN_WIN_Y 116
#elif DW2_REGION == DW2_REGION_DE /* German: '|' is u-umlaut, '}' o-umlaut in the font */
#define KAKUNIN_TEXT "Auf der Memory Card (8MB) (f|r PlayStation 2) ist nicht gen|gend Speicherplatz verf|gbar. F|r Dynasty Warriors II wird %d KB verf|gbarer Speicherplatz ben}tigt."
#define KAKUNIN_PROMPT "M}chten Sie beginnen?"
#define KAKUNIN_WIN_H 110
#define KAKUNIN_WIN_Y 116
#elif DW2_REGION >= DW2_REGION_EU
#define KAKUNIN_TEXT "There is insufficient free memory on the Memory Card (8MB) (for PlayStation 2). Dynasty Warriors II requires %d KB of free memory to save."
#define KAKUNIN_PROMPT "Will you begin?"
#define KAKUNIN_WIN_H 110 /* EU: smaller window, 14/22 glyphs */
#define KAKUNIN_WIN_Y 116
#elif DW2_REGION >= DW2_REGION_US
#define KAKUNIN_TEXT "There is insufficient free memory on the memory card (PS2). Dynasty Warriors 2 requires %d KB of free memory to save."
#define KAKUNIN_PROMPT "Will you begin?"
#define KAKUNIN_WIN_H 112
#define KAKUNIN_WIN_Y 124
#else
#define KAKUNIN_WIN_H 112
#define KAKUNIN_WIN_Y 124
#define KAKUNIN_TEXT "\203\201\203\202\203\212\201\133\203\112\201\133\203\150\201\151\202\157\202\162\202\121\201\152\202\314\213\363\202\253\227\145\227\312\202\252\225\163\221\253\202\265\202\304\202\242\202\334\202\267\201\102\012\220\136\201\105\216\117\232\240\226\263\221\157\202\314\203\146\201\133\203\136\202\360\203\132\201\133\203\165\202\267\202\351\202\311\202\315\045\144\202\152\202\141\210\310\217\343\225\113\227\166\202\305\202\267\201\102"
#define KAKUNIN_PROMPT "\202\261\202\314\202\334\202\334\202\305\212\112\216\156\202\265\202\334\202\267\202\251\201\110"
#endif

int MusouMCardGameStartKakunin(void)
{
    char buffer[256];
    unsigned int i = 0;
    int text, result, active, frame, status;
    KPutsClear();
    KPutsStandard();
    KWindowSize(420, KAKUNIN_WIN_H);
    KWindowPos(110, KAKUNIN_WIN_Y);
#if DW2_REGION >= DW2_REGION_EU
    KWindowMojiSize(14, 22);
#endif
    KWindowFCol(1);
    sprintf(buffer, KAKUNIN_TEXT, SAVE_CLUSTERS_REQUIRED);
    text = KPuts(buffer);
    InpYnReset();
    InpYN2Wait(KAKUNIN_PROMPT,
               Mc2Data.inputx, Mc2Data.inputy, PROMPT_NO);
    KPutsFade(text, 0, PROMPT_FADE_FRAMES);
    for (i = 0; i < PROMPT_TRANSITION_FRAMES; i++) {
        frame = wait_vsync();
        InpYNVifTrans(frame);
        KPutsVifTrans();
    }
    KPutsCaution(text, 1);
    result = 0;
    active = 1;
    ResetCardCheck();
    while (active) {
        frame = wait_vsync();
        Mc2GetInfo(Mc2Data.state % CARD_INFO_STEPS);
        if (Mc2Data.state == CARD_INFO_COMPLETE) {
            status = GameStartResult();
            if (status < 0) {
                if (status >= CARD_UNFORMATTED) {
                    result = 0;
                    InpYNClose();
                    active = 0;
                    continue;
                }
            }
            Mc2Data.state = 0;
            switch (InpYNRet()) {
            case PROMPT_YES:
                result = 1;
                InpYNClose();
                active = 0;
                break;
            case PROMPT_NO:
                result = 0;
                InpYNClose();
                active = 0;
                break;
            }
        }
        InpYNVifTrans(frame);
        KPutsVifTrans();
    }
    KPutsCaution(text, 0);
    KPutsFade(text, 1, PROMPT_FADE_FRAMES);
    for (i = 0; i < PROMPT_TRANSITION_FRAMES; i++) {
        frame = wait_vsync();
        InpYNVifTrans(frame);
        KPutsVifTrans();
    }
    wait_vsync();
    wait_vsync();
    InpYnReset();
    KPutsClear();
    return result;
}
