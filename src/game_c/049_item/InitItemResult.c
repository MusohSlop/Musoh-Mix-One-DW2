#include "049_item.h"

void InitItemResult(ItemResultState *state)
{
    int i;

    for (i = 0; i < 3; i++) {
        state->result[i].remaining = 0;
        state->result[i].value = 0;
    }
}
