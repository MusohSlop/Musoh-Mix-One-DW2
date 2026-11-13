#include "040_cobcon.h"

void SetCobj2MobjConnect(void)
{
    CobjMobj *m, *next;
    Cobject *c;
    int i;

    for (m = pMobjHead; m != 0; m = next) {
        next = m->next;
        if (m->kind == 8) {
            for (i = 0; i < 2; i++) {
                if (m->cobj[0]->link->connect[i] != 0) {
                    for (c = pCobjHead; c != 0; c = c->next) {
                        if (c->link != 0 && m->cobj[0]->link->connect[i] == c->link->no) {
                            m->cobj[i + 1] = c;
                            break;
                        }
                    }
                }
            }
        }
    }
}
