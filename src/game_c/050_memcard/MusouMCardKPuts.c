#include "050_memcard.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* A save can finish before the 16-frame fade has ended. Clear the line
   we are replacing, keeping the normal fade when leaving a window. */
extern void KPutsPlconClear(unsigned int id);
#endif

void MusouMCardKPuts(void)
{
    {
        MC2DATA *card = &Mc2Data;
        if (card->msg_prev != card->message && (unsigned int)card->message < 26) {
            if ((unsigned int)card->msg_text2 < MC2_TEXT_NONE) {
                KPutsFade(card->msg_text2, 1, 16);
                KPutsPlAnimeSet(card->msg_text2, 3, 16);
                card->msg_prev2 = 26;
                card->msg_text2 = MC2_TEXT_NONE;
            }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            KPutsPlconClear(card->msg_text);
#else
            KPutsFade(card->msg_text, 1, 16);
            KPutsPlAnimeSet(card->msg_text, 3, 16);
#endif
            KPutsStandard();
            KWindowSize(card->win_w, card->win_h);
            KWindowPos(card->win_x, card->win_y);
            KWindowSetCentering(1);
            #if DW2_REGION >= DW2_REGION_US
            KWindowMojiSize(card->moji_size, card->moji_pitch);
#else
            KWindowMojiSize(card->moji_size);
#endif
            card->msg_text = KPuts(mcmsg[card->language][card->message]);
            card->msg_prev = card->message;
            card->message = 26;
        }
    }
    {
        MC2DATA *card = &Mc2Data;
        if (card->msg_prev2 != card->message2 && (unsigned int)card->message2 < 26) {
#if DW2_REGION >= DW2_REGION_US
            switch ((unsigned int)card->message2) {
            case 8:
            case 9:
            case 10:
                if (!LocalMcGetInfo()) {
                    card->message2 = 1;
                }
                break;
            }
            {
                MC2DATA *card = &Mc2Data;
#endif
            if ((unsigned int)card->msg_text < MC2_TEXT_NONE) {
                KPutsFade(card->msg_text, 1, 16);
                KPutsPlAnimeSet(card->msg_text, 3, 16);
                card->msg_prev = 26;
                card->message = 0;
                card->msg_text = MC2_TEXT_NONE;
            }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            KPutsPlconClear(card->msg_text2);
#else
            KPutsFade(card->msg_text2, 1, 16);
            KPutsPlAnimeSet(card->msg_text2, 3, 16);
#endif
            KPutsStandard();
            KWindowSize(card->win_w, card->win_h);
            KWindowPos(card->win_x, card->win_y + card->win_h);
            KWindowSetCentering(1);
            #if DW2_REGION >= DW2_REGION_US
            KWindowMojiSize(card->moji_size, card->moji_pitch);
#else
            KWindowMojiSize(card->moji_size);
#endif
            card->msg_text2 = KPuts(mcmsg[card->language][card->message2]);
            card->msg_prev2 = card->message2;
            card->message2 = 26;
#if DW2_REGION >= DW2_REGION_US
            }
#endif
        }
    }
}
