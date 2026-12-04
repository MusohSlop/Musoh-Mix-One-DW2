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
int rand(void);
void g_EventSetMakeMouth(unsigned char chara, int mode, int no, int frames);

enum {
    SUPER_LINES_PER_GROUP = 7,
    FIXED_SUPER_BASE = 196
};

struct EventNameOffsetTable {
    int count;
    int offsets[0];
};

void g_SetEventSuper(int no, int mode, int group, int range, int chara, int fade, int frames)
{
    char buffer[272];
    const char *text;
    const int *entry;
    int length;
    int pick = 0;
#if DW2_REGION < DW2_REGION_US
    /* FAKEMATCH: the stored 1 sits in on from the switch join; local-alloc moves its set beside the
       store after sched1, so sched1 sees no li there and puts the memcpy a1 move before the store */
    int on;
    /* FAKEMATCH: size is set at entry and used once (local-alloc folds it back into the call); the
       entry set lengthens chara/frames in sched1 so the _sMotEveData high part keeps s8 */
    int size = 28;
#endif

    if (no < 0) {
        if (_sMotEveData.plcon_on[0]) {
            if (fade) {
                KPutsFade(_sMotEveData.plcon_id[0], 1, fade);
            } else {
                KPutsPlconClear(_sMotEveData.plcon_id[0]);
            }
        }
        return;
    }
    if (_sMotEveData.plcon_on[0]) {
        KPutsPlconClear(_sMotEveData.plcon_id[0]);
    }
    text = (const char *)_sMotEveData.name_file;
    entry = ((const struct EventNameOffsetTable *)text)->offsets;
    switch (mode) {
    case 0:
        pick = group * SUPER_LINES_PER_GROUP + no + rand() % range;
        entry += pick;
        break;
    case 1:
        entry += no + FIXED_SUPER_BASE;
        break;
    }
#if DW2_REGION < DW2_REGION_US
    /* FAKEMATCH: deferred plcon_on value (see on) */
    on = 1;
#endif
    text += *entry;
    length = strstr(text, "\n") - text + 1;
    if (length >= 3) {
#if DW2_REGION >= DW2_REGION_US
        _sMotEveData.plcon_on[0] = 1;
        memcpy(buffer, text, length);
        buffer[length] = 0;
#if DW2_REGION >= DW2_REGION_FR
        KWindowMojiSize(13, 24);
        KWindowPos(16, 432);
#else
        if ((length - 2) * 16 < 624) {
            KWindowMojiSize(16, 28);
        }
#endif
#if DW2_REGION >= DW2_REGION_FR
#elif DW2_REGION >= DW2_REGION_EU
        KWindowPos(16, 416);
#else
        KWindowPos(16, 352);
#endif
#else
        _sMotEveData.plcon_on[0] = on;
        memcpy(buffer, text, length);
        buffer[length] = 0;
        KWindowMojiSize(size);
        KWindowPos((640 - (length / 2 - 1) * 28) >> 1, 404);
#endif
        _sMotEveData.plcon_id[0] = KPuts(buffer);
        if (fade) {
            KPutsFade(_sMotEveData.plcon_id[0], 0, fade);
        }
        if (mode == 0) {
            g_EventSetMakeMouth(chara, 0, pick, frames);
        }
    }
}
