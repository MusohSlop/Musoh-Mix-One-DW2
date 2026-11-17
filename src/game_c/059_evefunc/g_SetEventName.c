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

    if (no < 0) {
        if (_sMotEveData.plcon_on[1]) {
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
        memcpy(buffer, text, length);
        buffer[length] = 0;
        KWindowMojiSize(24);
        KWindowPos((640 - (length / 2 - 1) * 24) >> 1, 337);
        _sMotEveData.plcon_id[1] = KPuts(buffer);
        if (fade) {
            KPutsFade(_sMotEveData.plcon_id[1], 0, fade);
        }
    }
}
