/* port/src/field_slots.c: UNIT COUNT, every group of a battle on the field (include/field_slots.h).

   A battle loaded above 0% gets DW2_FIELD_MAX slots in a block of their own (taken once, kept for the
   next battle), and a shadow of each piece of memory that holds slots: unit_group's block, group_info and the
   groups' snapshots (named_memory.c dw2_enemy_check). The shadow holds each slot's high byte at its low byte's
   offset; it is cleared when the battle opens, before the game gives its groups their slots (all 145, "none").
   At 0% the battle's slots are the PS2's 145, from the game's heap (memalign, as on the PS2), and no
   shadow is read or written. The slots no group is given (low byte 145-255) stay inactive: the game marks every
   slot so when the battle opens (init_comalgo, load_comalgo) and its walks over the slots pass them by. */
#include "field_slots.h"
#include "pc_mods.h"

void *dw2_big_alloc(unsigned int size);
void *memalign(__SIZE_TYPE__ align, __SIZE_TYPE__ n);
void free(void *p);
void *memset(void *p, int c, __SIZE_TYPE__ n);
void dw2_log(const char *a, const char *b);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);

extern unsigned char group_info[];            /* 016_comalgo: 2 x 255 records of 0x50 bytes */
extern unsigned char dw2_enemy_check[];       /* named_memory.c: the groups' snapshots, 2 x 255 x 16 bytes */
#define GROUPS_BYTES (2u * 255u * 0x50u)
#define CHECK_BYTES (2u * 255u * 16u)

int dw2_field_slots = 145;
unsigned int dw2_field_bytes;

static unsigned char *block, *block_hi, *groups_hi, *check_hi;
static unsigned int block_size;
static unsigned char stray;                   /* the shadow of a slot byte found nowhere above (logged once) */

/* A slot byte can belong to any of three independent arrays. Test addresses
   as unsigned integers before doing pointer arithmetic in the right array. */
static unsigned char *shadow_at(const void *at, const void *base, unsigned int size,
                                unsigned char *shadow)
{
    __UINTPTR_TYPE__ offset = (__UINTPTR_TYPE__)at - (__UINTPTR_TYPE__)base;
    return shadow && offset < size ? shadow + offset : 0;
}

unsigned char *dw2_field_hi(const void *at)
{
    unsigned char *high;
    static int told;
    high = shadow_at(at, block, block_size, block_hi);
    if (!high)
        high = shadow_at(at, group_info, GROUPS_BYTES, groups_hi);
    if (!high)
        high = shadow_at(at, dw2_enemy_check, CHECK_BYTES, check_hi);
    if (high)
        return high;
    if (!told) {
        char line[96];
        told = 1;
        snprintf(line, sizeof line, "a slot outside the field's memory at %p (its high byte is lost)", at);
        dw2_log("unit count: ", line);
    }
    stray = 0;
    return &stray;
}

void *dw2_field_open(unsigned int each)
{
    if (!MOD(UNIT_PERCENT)) {
        dw2_field_slots = 145;
        dw2_field_bytes = 145u * each;
        return memalign(16, dw2_field_bytes);
    }
    if (!block) {
        char line[96];
        block_size = DW2_FIELD_MAX * each;
        block = dw2_big_alloc(block_size);
        block_hi = dw2_big_alloc(block_size);
        groups_hi = dw2_big_alloc(GROUPS_BYTES);
        check_hi = dw2_big_alloc(CHECK_BYTES);
        snprintf(line, sizeof line, "%u slots for groups on the field, %u KB beside the heap", DW2_FIELD_MAX,
                 (2u * block_size + GROUPS_BYTES + CHECK_BYTES) >> 10);
        dw2_log("unit count: ", line);
    }
    memset(block_hi, 0, block_size);
    memset(groups_hi, 0, GROUPS_BYTES);
    memset(check_hi, 0, CHECK_BYTES);
    dw2_field_slots = (int)DW2_FIELD_MAX;
    dw2_field_bytes = block_size;
    return block;
}

void dw2_field_close(void *p)
{
    dw2_field_bytes = 0;
    if (p && p == (void *)block)
        dw2_field_slots = 145;
    else
        free(p);
}
