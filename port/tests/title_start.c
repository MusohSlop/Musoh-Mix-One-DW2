/* The title must draw its whole sprite without querying the active device.
   Link the game unit without the prompt service and check the actual draw words. */
#include <assert.h>
#include <string.h>
#include "dw2_draw2d.h"

extern void TITLE_StartDraw(void);

int dw2_frame_parity, TitleStartDisp, TitleStartAlpha;
_Alignas(16) unsigned char TitleStartPkt[2 * 224], gVif1Packet[2 * 32];
static d2_u64 sprite[7];
static int words, draws;

void d2_open(const void *object, unsigned int qwc)
{
    assert(object == TitleStartPkt + 224 * dw2_frame_parity && qwc == 14);
    assert(TitleStartDisp && !draws);
    words = 0;
}

void d2_tag(int pre, d2_u64 prim) { assert(!pre && !prim); }
void d2_tag_end(void) {}
void d2_ads(const d2_u64 *pairs, int n) { assert(pairs && n == 7); }

void d2_word(int reg, d2_u64 value)
{
    static const int regs[] = { 7, 0, 1, 3, 5, 3, 5 };
    assert(words < 7 && reg == regs[words] && value == sprite[words]);
    words++;
}

void d2_close(void *packet)
{
    assert(packet == gVif1Packet + 32 * dw2_frame_parity && words == 7);
    draws++;
}

int main(void)
{
    for (int i = 0; i < 2; i++) {
        dw2_frame_parity = i;
        draws = 0;
        TitleStartDisp = 0;
        TITLE_StartDraw();
        assert(!draws);

        /* Distinct UV and position words catch cropping or recentering. */
        for (int j = 0; j < 7; j++) sprite[j] = 0x12000340ULL + i * 256 + j * 16;
        memcpy(TitleStartPkt + 224 * i + 160, sprite, sizeof sprite);
        TitleStartDisp = 1;
        TitleStartAlpha = i ? 32 : 128;
        sprite[2] = 0x100808080ULL | ((d2_u64)TitleStartAlpha << 24);
        TITLE_StartDraw();
        assert(draws == 1);
    }
    return 0;
}
