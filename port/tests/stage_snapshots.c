/* Synthetic large stage and particle queue. No game data or display. */
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "../src/native_stage.c"

int dw2_frame_parity;
static unsigned marks;
void *dw2_big_alloc(unsigned int bytes) { return calloc(1, bytes); }
void dw2_log(const char *a, const char *b) { (void)a; (void)b; assert(0); }
void r_list_job(void *packet, unsigned int imm) { (void)packet; (void)imm; ++marks; }

int main(void)
{
    static u32 block[OUT_QW * 4], particle[4][53];
    u32 s = slot_now();
    for (unsigned i = 0; i < SNAP_BYTES / (OUT_QW * 16); i++) {
        block[0] = i;
        assert(dw2_native_ref(0, block, OUT_QW));
    }
    assert(snap_used[s] == SNAP_BYTES);
    unsigned first = nbjobs[s];
    block[0] = 0xabcd;
    assert(dw2_native_ref(0, block, 1));
    block[0] = 0xdead;
    assert(bjobs[s][0].data[0] == 0 && bjobs[s][first].data[0] == 0xabcd);
    assert(snap[s]->next && active_page[s] == snap[s]->next);
    assert(dw2_native_particle_env(0, block, block, block, block));
    assert(njobs[s] == 1 && jobs[s][0].batch[0] == 0xdead);
    /* Leave room for only part of the next job. It must start on a new page. */
    snap_used[s] = SNAP_BYTES - 12 * 16;
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 53; ++j) particle[i][j] = i*53+j;
    assert(dw2_native_particle_blocks(0, particle, 4, sizeof particle[0]));
    assert(njobs[s] == 2 && jobs[s][1].qwc == 48);
    for (int i = 0; i < 4; ++i)
        assert(!memcmp(jobs[s][1].batch + i * 48, particle[i], 48 * sizeof(u32)));
    assert(marks == first + 3 && jobs[s][0].batch[0] == 0xdead);
    snapshot_page *extra = snap[s]->next;
    for (int i = 0; i < SLOTS; ++i) {
        dw2_frame_parity ^= 1;
        slot_now();
    }
    assert(snap_used[s] == 0 && active_page[s] == snap[s]);
    assert(snap_reserve(s, SNAP_BYTES / 16));
    assert(snap_reserve(s, 1) == (u32 *)extra->bytes);
    return 0;
}
