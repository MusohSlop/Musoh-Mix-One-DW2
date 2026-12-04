#include "region.h"
#include "059_evefunc.h"

void KPutsFade(int id, int mode, int frames);
int KPuts(char *text);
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

enum { FIXED_NAME_BASE = 196 };

struct EventNameOffsetTable {
    int count;
    int offsets[0];
};

void g_SetEventName(int no, int fade)
{
#if DW2_REGION >= DW2_REGION_US
    char buffer[272];
#else
    char buffer[288];
#endif
    const char *text;
    const int *names;
    int length;
    int never; /* FAKEMATCH: see the length >= 3 block */

    if (no < 0) {
        never = _sMotEveData.plcon_on[1];
        if (never) {
            if (fade) {
                KPutsFade(_sMotEveData.plcon_id[1], 1, fade);
            } else {
                KPutsPlconClear(_sMotEveData.plcon_id[1]);
            }
        }
        return;
    }
    if (_sMotEveData.plcon_on[1]) {
        KPutsPlconClear(_sMotEveData.plcon_id[1]);
    }
    text = (const char *)_sMotEveData.name_file;
    names = &((const struct EventNameOffsetTable *)text)->offsets[FIXED_NAME_BASE];
    text += names[no];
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
           li, as in the original. never's real life in the no < 0 branch gives it a hard register
           (v1), so the USE needs no stack slot. */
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
