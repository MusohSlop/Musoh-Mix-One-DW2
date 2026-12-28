/* During a lockstep replay a load can advance vblank_count while DW2_PAD
   stays on one tick. Recorded prompt changes must wait for the input. */
#include <assert.h>
#include <stdlib.h>
#include "dw2_host.h"
#include "dw2_prompts.h"
#include "dw2_prompts_draw.h"

dw2_host_api *dw2_host;
static unsigned int blank, tick;
unsigned int dw2_vblanks(void) { return blank; }
unsigned int dw2_script_clock(void) { return tick; }

int main(void)
{
    assert(!setenv("DW2_PROMPTS", "switch,xbox@20,keyboard@30,original@40", 1));
    assert(dw2_prompts_on() == DW2_PROMPT_SWITCH);
    tick = 19;
    blank = 300;
    assert(dw2_prompts_on() == DW2_PROMPT_SWITCH);
    tick++;
    blank++;
    assert(dw2_prompts_on() == DW2_PROMPT_XBOX);
    blank += 120;
    assert(dw2_prompts_on() == DW2_PROMPT_XBOX);
    tick = 30;
    blank++;
    assert(dw2_prompts_on() == DW2_PROMPT_KEYS);
    tick = 40;
    blank++;
    assert(dw2_prompts_on() == DW2_PROMPT_GAME);
    return 0;
}
