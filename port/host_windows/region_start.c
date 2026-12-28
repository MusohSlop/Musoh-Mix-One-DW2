/* Windows x64. The generated tables describe differences between the native
   releases. The game, host and renderer all run inside this one process. */
#include <stddef.h>
#include <string.h>
#include "dw2_regions.h"

typedef void (*game_function)(void);
struct initial_bytes {
    unsigned regions;
    unsigned char *dest;
    const unsigned char *source;
    unsigned size;
};
struct initial_pointer {
    unsigned regions;
    unsigned char *dest;
    const unsigned char *source;
};

#include "region_tables.inc"

#define ELEMENTS(a) (sizeof(a) / sizeof((a)[0]))

extern int dw2_image_region;
game_function dw2_region_targets[ELEMENTS(implementations[0])];

/* host_first calls this once, after detecting the disc and before any
   game constructors run. A language change restarts this same program. */
int dw2_select_region(int region)
{
    size_t i;
    unsigned which;
    if (region < 0 || region >= DW2_REGIONS || dw2_image_region != -1)
        return 0;
    which = 1u << region;
    memcpy(dw2_region_targets, implementations[region], sizeof dw2_region_targets);
    for (i = 0; i < ELEMENTS(initial_bytes); ++i) {
        const struct initial_bytes *item = &initial_bytes[i];
        if (item->regions & which)
            memcpy(item->dest, item->source, item->size);
    }
    for (i = 0; i < ELEMENTS(initial_pointers); ++i) {
        const struct initial_pointer *item = &initial_pointers[i];
        if (item->regions & which)
            memcpy(item->dest, &item->source, sizeof item->source);
    }
    dw2_image_region = region;
    return 1;
}

/* Keep the game unit constructors in the selected link plan's order.
   The shared port has its own startup functions at their usual priorities. */
__attribute__((constructor)) static void initialize_game_units(void)
{
    game_function *const *next = game_initializers[dw2_image_region];
    while (*next) {
        (**next)();
        ++next;
    }
}
