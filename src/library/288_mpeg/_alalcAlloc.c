#include "288_mpeg.h"

u_char *_alalcAlloc(_alalc *a, int size, int align)
{
    u_char *p = (u_char *)(((u_int)a->cur + align - 1) / align * align);
    if (p + size <= a->top + a->size) {
        a->cur = p + size;
        return p;
    }
    _Error("work area size is too small");
    return 0;
}
