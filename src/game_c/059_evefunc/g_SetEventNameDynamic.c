#include "059_evefunc.h"

void KPutsFade(int id, int mode, int frames);
int KPuts(char *text);
void KWindowMojiSize(int size);
void KWindowPos(int x, int y);
void *memcpy(void *, const void *, unsigned int);
char *strstr(const char *, const char *);

void g_SetEventNameDynamic(int fade, int unused, int index)
{
    char buffer[288];
    char *text;
    int length;

    index += 296;
    if (_sMotEveData.plcon_on[1]) {
        KPutsPlconClear(_sMotEveData.plcon_id[1]);
    }
    text = (char *)_sMotEveData.name_file + _sMotEveData.name_file->offset[_sMotEveData.name_stage * 8 + index];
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
