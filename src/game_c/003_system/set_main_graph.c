#include "003_system.h"
#include "194_graphdev.h"

extern Config gDBuff;
extern char gbCrtBCol_R, gbCrtBCol_G, gbCrtBCol_B;
extern void sceGsResetGraph(short, short, short, short);
extern void sceGsSetDefDBuffDc(sceGsDBuffDc *, short, short, short, short, short, short);
extern void SetGsRegster(u64, u64);
extern void set_dimx(int);
extern void init_texture_buffer(void);

void set_main_graph(void)
{
    gResH = 640;
    gResV = 216;
    gInterraceMode = 1;
    gpDBuffPtr = (Config *)((int)&gDBuff | 0x20000000);
    gResV_div = (gInterraceMode ^ 1) ? 1 : 2;
    gScreenX = 0x800 - gResH / 2;
    gScreenY = 0x800 - gResV / 2;
    sceGsResetGraph(0, 1, 2, gInterraceMode);
    sceGsSetDefDBuffDc((sceGsDBuffDc *)gpDBuffPtr, 2, gResH, gResV, 2, 50, 1);
    ((u64 *)gpDBuffPtr)[0] &= ~2;
    ((u64 *)gpDBuffPtr)[5] &= ~2;
    SetGsRegster(20, 97);
    SetGsRegster(21, 97);
    set_dimx(0);
    ((u64 *)gpDBuffPtr)[24] |= 1;
    ((u64 *)gpDBuffPtr)[40] |= 1;
    ((u64 *)gpDBuffPtr)[70] |= 1;
    ((u64 *)gpDBuffPtr)[86] |= 1;
    init_texture_buffer();
    gClearColor = 0x3f80000080000000ULL;
    gbCrtOnFlag = 0;
    gbCrtBCol_R = 0;
    gbCrtBCol_G = 0;
    gbCrtBCol_B = 0;
}
