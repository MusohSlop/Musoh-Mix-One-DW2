/* Profile note: cc 2.9-ee-990721 (EE_DI unit). Same assembler blocker as sceSifSetRpcQueue: the
   original has 991111a's NOP padding of the noreorder short loop (lw; nop x4; bnezl) and
   2.10-ee-001003-1's ei in the jr delay slot. */
#include "370_sifrpc.h"
#include "ee_macros.h"

void sceSifRegisterRpc(sceSifServeData *sd, unsigned int command, sceSifRpcFunc func, void *buff,
                       sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *qd)
{
    sceSifServeData *p;

    EE_DI();
    sd->next = 0;
    sd->link = 0;
    sd->command = command;
    sd->func = func;
    sd->buff = buff;
    sd->cfunc = cfunc;
    sd->cbuff = cbuff;
    sd->base = qd;
    if (qd->link == 0)
        qd->link = sd;
    else {
        for (p = qd->link; p->link != 0; p = p->link)
            ;
        p->link = sd;
    }
    EE_EI();
}
