#include "059_evefunc.h"

void KPutsFade(int id, int mode, int frames);
int KPuts(char *text);
void KWindowMojiSize(int size);
void KWindowPos(int x, int y);
void *memcpy(void *, const void *, unsigned int);
char *strstr(const char *, const char *);

enum { FIXED_NAME_BASE = 196 };

struct EventNameOffsetTable {
    int count;
    int offsets[0];
};

void g_SetEventName(int no, int fade)
{
    char buffer[288];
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
        _sMotEveData.plcon_id[1] = KPuts(buffer);
        if (fade) {
            KPutsFade(_sMotEveData.plcon_id[1], 0, fade);
        }
    }
}
