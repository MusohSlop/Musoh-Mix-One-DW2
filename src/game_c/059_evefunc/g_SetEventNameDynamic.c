#include "059_evefunc.h"

void KPutsFade(int id, int mode, int frames);
int KPuts(const char *text);
void KWindowMojiSize(int size);
void KWindowPos(int x, int y);
void *memcpy(void *, const void *, unsigned int);
char *strstr(const char *, const char *);

enum {
    DYNAMIC_NAME_BASE = 296,
    NAME_OFFSETS_PER_STAGE = 8
};

struct EventNameOffsetTable {
    int count;
    int offsets[0];
};

static __inline__ int event_name_offset(const struct EventNameOffsetTable *file, int slot)
{
    const int *p = file->offsets;
    p += _sMotEveData.name_stage * NAME_OFFSETS_PER_STAGE + slot;
    return *p;
}

void g_SetEventNameDynamic(int fade, int unused, int index)
{
    char buffer[288];
    const char *text;

    if (_sMotEveData.plcon_on[1]) {
        KPutsPlconClear(_sMotEveData.plcon_id[1]);
    }
    text = (const char *)_sMotEveData.name_file;
    text += event_name_offset((const struct EventNameOffsetTable *)text, index + DYNAMIC_NAME_BASE);
    index = strstr(text, "\n") - text + 1;
    if (index >= 3) {
        _sMotEveData.plcon_on[1] = 1;
        memcpy(buffer, text, index);
        buffer[index] = 0;
        KWindowMojiSize(24);
        KWindowPos((640 - (index / 2 - 1) * 24) >> 1, 337);
        _sMotEveData.plcon_id[1] = KPuts(buffer);
        if (fade) {
            KPutsFade(_sMotEveData.plcon_id[1], 0, fade);
        }
    }
}
