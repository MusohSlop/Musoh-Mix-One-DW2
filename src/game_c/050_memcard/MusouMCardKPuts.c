#include "050_memcard.h"

void MusouMCardKPuts(void)
{
    {
        MC2DATA *card = &Mc2Data;
        if (card->msg_prev != card->message && (unsigned int)card->message < 26) {
            if ((unsigned int)card->msg_text2 < 256) {
                KPutsFade(card->msg_text2, 1, 16);
                KPutsPlAnimeSet(card->msg_text2, 3, 16);
                card->msg_prev2 = 26;
                card->msg_text2 = 256;
            }
            KPutsFade(card->msg_text, 1, 16);
            KPutsPlAnimeSet(card->msg_text, 3, 16);
            KPutsStandard();
            KWindowSize(card->win_w, card->win_h);
            KWindowPos(card->win_x, card->win_y);
            KWindowSetCentering(1);
            KWindowMojiSize(card->moji_size);
            card->msg_text = KPuts(mcmsg[card->language][card->message]);
            card->msg_prev = card->message;
            card->message = 26;
        }
    }
    {
        MC2DATA *card = &Mc2Data;
        if (card->msg_prev2 != card->message2 && (unsigned int)card->message2 < 26) {
            if ((unsigned int)card->msg_text < 256) {
                KPutsFade(card->msg_text, 1, 16);
                KPutsPlAnimeSet(card->msg_text, 3, 16);
                card->msg_prev = 26;
                card->message = 0;
                card->msg_text = 256;
            }
            KPutsFade(card->msg_text2, 1, 16);
            KPutsPlAnimeSet(card->msg_text2, 3, 16);
            KPutsStandard();
            KWindowSize(card->win_w, card->win_h);
            KWindowPos(card->win_x, card->win_y + card->win_h);
            KWindowSetCentering(1);
            KWindowMojiSize(card->moji_size);
            card->msg_text2 = KPuts(mcmsg[card->language][card->message2]);
            card->msg_prev2 = card->message2;
            card->message2 = 26;
        }
    }
}
