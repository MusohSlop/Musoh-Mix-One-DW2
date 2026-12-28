/* Replacing a status line must not leave the previous text fading over it. */
#include <assert.h>
#include "050_memcard.h"
#include "pc_save_text.h"

extern void Mc2InitData(void);
MC2DATA Mc2Data;
const char *mcmsg[2][26] = { { PCS_MESSAGES }, { PCS_MESSAGES } };

static int lines, cleared, faded, drawn;
static const char *visible;

void KPutsStandard(void) {}
void KWindowSize(int w, int h) {}
void KWindowPos(int x, int y) {}
void KWindowSetCentering(int on) {}
#if DW2_REGION >= DW2_REGION_US
void KWindowMojiSize(int size, int pitch) {}
int LocalMcGetInfo(void) { return 1; }
#else
void KWindowMojiSize(int size) {}
#endif

int KPuts(const char *text)
{
    assert(text && *text);
    visible = text;
    drawn = ++lines;
    return drawn;
}

void KPutsPlconClear(unsigned int id)
{
    if (id < MC2_TEXT_NONE) {
        assert(id == (unsigned int)drawn);
        cleared = drawn;
    }
}

void KPutsFade(int id, int mode, int frames)
{
    assert(id == drawn && mode == 1 && frames == 16);
    faded = id;
}

void KPutsPlAnimeSet(unsigned int id, int mode, int frames)
{
    assert(id == (unsigned int)faded && mode == 3 && frames == 16);
}

int main(void)
{
    Mc2InitData();
    /* The game advances from checking to saving to success within one fade. */
    MusouMCardKPuts();
    assert(drawn == 1 && !cleared && !faded && visible == mcmsg[0][0]);
    Mc2Data.message = 19;
    MusouMCardKPuts();
    assert(drawn == 2 && cleared == 1 && !faded && visible == mcmsg[0][19]);
    Mc2Data.message = 11;
    MusouMCardKPuts();
    assert(drawn == 3 && cleared == 2 && !faded && visible == mcmsg[0][11]);
    /* Moving to the second window can still fade out the first window. */
    Mc2Data.message2 = 6;
    MusouMCardKPuts();
    assert(drawn == 4 && cleared == 2 && faded == 3 && visible == mcmsg[0][6]);
    Mc2Data.message = 26;
    Mc2Data.message2 = 10;
    MusouMCardKPuts();
    assert(drawn == 5 && cleared == 4 && faded == 3 && visible == mcmsg[0][10]);
    return 0;
}
