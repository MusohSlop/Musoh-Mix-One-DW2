/* port/src/field_slots.c: EVERY UNIT DRAWN, every group of a battle on the field (include/field_slots.h).

   A battle loaded with the switch on gets DW2_FIELD_MAX slots in a block of their own (taken once, kept for the
   next battle), and a shadow of each piece of memory that holds slots: unit_group's block, group_info and the
   groups' snapshots (named_memory.c dw2_enemy_check). The shadow holds each slot's high byte at its low byte's
   offset; it is cleared when the battle opens, before the game gives its groups their slots (all 145, "none").
   Without the switch the battle's slots are the PS2's 145, from the game's heap (memalign, as on the PS2), and no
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

static unsigned char *block, *block_hi, *groups_hi, *check_hi;
static unsigned int block_size;
static unsigned char stray;                   /* the shadow of a slot byte found nowhere above (logged once) */

static int inside(const unsigned char *p, const unsigned char *base, unsigned int size)
{
    return base && (__UINTPTR_TYPE__)(p - base) < size;
}

unsigned char *dw2_field_hi(const void *at)
{
    const unsigned char *p = at;
    static int told;
    if (inside(p, block, block_size))
        return block_hi + (p - block);
    if (inside(p, group_info, GROUPS_BYTES))
        return groups_hi + (p - group_info);
    if (inside(p, dw2_enemy_check, CHECK_BYTES))
        return check_hi + (p - dw2_enemy_check);
    if (!told) {
        char line[96];
        told = 1;
        snprintf(line, sizeof line, "a slot outside the field's memory at %p (its high byte is lost)", at);
        dw2_log("every unit drawn: ", line);
    }
    stray = 0;
    return &stray;
}

void *dw2_field_open(unsigned int each)
{
    if (!MOD(ALL_UNITS)) {
        dw2_field_slots = 145;
        return memalign(16, 145u * each);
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
        dw2_log("every unit drawn: ", line);
    }
    memset(block_hi, 0, block_size);
    memset(groups_hi, 0, GROUPS_BYTES);
    memset(check_hi, 0, CHECK_BYTES);
    dw2_field_slots = (int)DW2_FIELD_MAX;
    return block;
}

void dw2_field_close(void *p)
{
    if (p && p == (void *)block)
        dw2_field_slots = 145;
    else
        free(p);
}
