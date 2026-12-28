/* The camera and the director's two animated tiles use the same
   aperture. Compile once for each field height. No game files needed. */
#include <assert.h>
#include "../../src/game_c/059_evefunc/g_EventSetCinemaScope.c"

MotEveData _sMotEveData;
CineData _sCineData[2];
CineManager _sCineMger;
int dw2_mods[DW2_MOD_COUNT];
static int pad, count, ys[4];

int dw2_pc_wide(void) { return pad; }
void d2_open(const void *object, unsigned int qwc) {}
void d2_tag(int pre, d2_u64 prim) {}
void d2_tag_end(void) {}
void d2_ad(int reg, d2_u64 value) {}
void d2_close(void *packet) {}
void d2_word(int reg, d2_u64 value)
{
    if (reg == 5) {
        assert(count < 4);
        ys[count++] = (value >> 16) & 65535;
    }
}

static void check_shot(int kind, int hidden)
{
    const int lines = DW2_REGION >= DW2_REGION_EU ? 256 : 216;
    int stage = kind >= 5, half = lines / 2;
    int limit = dw2_event_bar(stage ? pad : 0, lines);
    float zoom = dw2_event_zoom(stage ? pad : 0, lines);
    int previous = 0;
    /* No part of the original visible area can end up behind a bar. */
    assert(zoom >= 1 && 320 * zoom <= 320 + pad + 0.001f);
    assert((half - 32) * zoom <= half - limit + 0.001f);
    assert(half - limit - (half - 32) * zoom < 1);
    if (!stage || !pad) assert(zoom == 1 && limit == 32);
    if (stage && pad == 240) assert(limit == 0 && zoom > 1);

    _sMotEveData.kind = kind;
    assert(dw2_stage_event() == stage);
    dw2_mods[MOD_NO_BLACK_BARS] = hidden;
    _sCineMger = (CineManager){1, 1, 32, 32};
    for (int tick = 1; tick <= 32; tick++) {
        int index = tick & 1;
        CineTile *tiles = _sCineData[index].tile;
        tiles[0].y0 = (2048 - half) * 16;
        tiles[1].y1 = (2048 + half) * 16;
        count = 0;
        g_EventSetCinemaScope(0, index);
        assert(_sCineMger.mode == 32 - tick);
        /* The shared frame packets retain the original animation. */
        assert(tiles[0].y1 - tiles[0].y0 == tick * 16);
        assert(tiles[1].y1 - tiles[1].y0 == tick * 16);
        if (hidden || !limit) {
            assert(!count);
        } else {
            int height = tick * 16 * limit / 32;
            if (!height) { assert(!count); continue; }
            assert(count == 4 && ys[1] - ys[0] == height && ys[3] - ys[2] == height);
            assert(ys[0] == tiles[0].y0 && ys[3] == tiles[1].y1 && height >= previous);
            previous = height;
        }
    }
}

int main(void)
{
    const int pads[] = {0, 64, 107, 240};
    for (int i = 0; i < 4; i++) {
        pad = pads[i];
        assert(dw2_wide_event(2, pad) == (pad > 0));
        assert(!dw2_wide_event(0x12, pad) && !dw2_wide_event(0, pad));
        for (int hidden = 0; hidden <= 1; hidden++) {
            check_shot(0, hidden);
            check_shot(4, hidden);
            check_shot(5, hidden);
            check_shot(11, hidden);
        }
    }
    return 0;
}
