#include "region.h"
#include "059_evefunc.h"

void KPutsFade(int id, int mode, int frames);
int KPuts(const char *text);
#if DW2_REGION >= DW2_REGION_US
void KWindowMojiSize(int pitch, int size);
#else
void KWindowMojiSize(int size);
#endif
void KWindowPos(int x, int y);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
void *memcpy(void *, const void *, unsigned int);
#endif
char *strstr(const char *, const char *);

enum {
    DYNAMIC_NAME_BASE = 296,
    NAME_OFFSETS_PER_STAGE = 8
};

struct EventNameOffsetTable {
    int count;
    int offsets[0];
};

void g_SetEventNameDynamic(int fade, int unused, int index)
{
#if DW2_REGION >= DW2_REGION_US
    char buffer[272];
#else
    char buffer[288];
#endif
    const char *text;
    const int *entry;
    int length;
    int slot;
    int never; /* FAKEMATCH: see the length >= 3 block */

    if (_sMotEveData.plcon_on[1]) {
        KPutsPlconClear(_sMotEveData.plcon_id[1]);
    }
    text = (const char *)_sMotEveData.name_file;
    slot = index + DYNAMIC_NAME_BASE;
    entry = ((const struct EventNameOffsetTable *)text)->offsets;
    entry += _sMotEveData.name_stage * NAME_OFFSETS_PER_STAGE + slot;
    never = *entry;
    text += never;
    length = strstr(text, "\n") - text + 1;
    if (length >= 3) {
#if DW2_REGION >= DW2_REGION_US
        _sMotEveData.plcon_on[1] = 1;
        memcpy(buffer, text, length);
        buffer[length] = 0;
        KWindowMojiSize(13, 24);
#if DW2_REGION >= DW2_REGION_FR
        KWindowPos(16, 384);
#elif DW2_REGION >= DW2_REGION_EU
        KWindowPos(16, 360);
#else
        KWindowPos(16, 296);
#endif
#else
        _sMotEveData.plcon_on[1] = 1;
        /* FAKEMATCH: (never << 1) & 1 is always 0. cse cannot fold it; combine folds it by nonzero
           bits and deletes the never = length & 1 set, then emits a (use never) at the head of this
           block for the orphaned death note. That zero-byte USE takes the second sched2 slot beside
           li, as in the original. never's real life as the name offset value above gives it
           a hard register (v1), so the USE needs no stack slot. The two insns also lengthen
           text's life by 2 and length's by 1, so global-alloc ranks length (12/17) above text
           (14/20): length gets s0, text s1. */
        never = length & 1;
        memcpy(buffer, text, length + ((never << 1) & 1));
        buffer[length] = 0;
        KWindowMojiSize(24);
        KWindowPos((640 - (length / 2 - 1) * 24) >> 1, 337);
#endif
        _sMotEveData.plcon_id[1] = KPuts(buffer);
        if (fade) {
            KPutsFade(_sMotEveData.plcon_id[1], 0, fade);
        }
    }
}
