/* Field offsets are inferred from instructions; identifiers are descriptive. */
typedef struct {
    short remaining;
    short value;
} ItemResultEntry;
typedef struct {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char prefix[__SIZEOF_POINTER__ == 8 ? 0x280 : 0x240];   /* (64-bit: a unit, past its 0x230-byte frame) */
#else
    unsigned char prefix[0x240];
#endif
    ItemResultEntry result[3];
} ItemResultState;

/* Exact match with preserved EE GCC 2.9-ee-991111, -O2 -G0. */
void RenewItemResult(ItemResultState *state)
{
    int i;
    unsigned char *body = (unsigned char *)state + 0x50;
    ItemResultEntry *entry = state->result;
    for (i = 0; i < 3; i++, entry++) {
        if (entry->remaining > 0) {
            entry->remaining--;
            if (entry->remaining <= 0)
                *(unsigned short *)(body + 0x198) &= ~(1 << (i + 2));
        }
    }
}
