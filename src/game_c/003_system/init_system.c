#include "003_system.h"

typedef struct DmaChan { int chcr; } DmaChan;
extern char *iop_modules[];
extern DmaChan *gDrawDmaChan, *gVU1DmaChan;
static void (*gUserCallBack)(void);
extern volatile unsigned char gbCrtBCol_R, gbCrtBCol_G, gbCrtBCol_B;
extern void sceSifInitRpc(int);
extern int sceCdInit(int);
extern int sceSifRebootIop(const char *);
extern int sceSifSyncIop(void);
extern int sceFsReset(void);
extern int sceSifLoadModule(const char *, int, const char *);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern void sceDevVif0Reset(void), sceDevVu0Reset(void), sceDevVif1Reset(void), sceDevVu1Reset(void);
extern int sceDmaReset(int);
extern void sceGsResetPath(void);
extern DmaChan *sceDmaGetChan(int);
extern void set_main_graph(void), McInit(void), init_pad(void), set_main_callback(void);
extern int wait_vsync(void);

void init_system(void)
{
    char path[256];
    int i;

    sceSifInitRpc(0);
    while (!sceCdInit(0))
        ;
    while (!sceSifRebootIop("cdrom0:\\MODULES\\IOPRP153.IMG;1"))
        ;
    while (!sceSifSyncIop())
        ;
    sceSifInitRpc(0);
    sceCdInit(0);
    sceFsReset();
    for (i = 0; iop_modules[i]; i++) {
        strcpy(path, "cdrom0:");
        strcat(path, iop_modules[i]);
        strcat(path, ";1");
        sceSifLoadModule(path, 0, "");
    }
    sceDevVif0Reset();
    sceDevVu0Reset();
    sceDevVif1Reset();
    sceDevVu1Reset();
    sceDmaReset(1);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    sceGsResetPath();               /* (PC: there is no drawing path to reset) */
#endif
    gDrawDmaChan = sceDmaGetChan(2);
    gDrawDmaChan->chcr |= 0x40;
    gVU1DmaChan = sceDmaGetChan(1);
    gVU1DmaChan->chcr &= ~0x40;
    set_main_graph();
    McInit();
    init_pad();
    gUserCallBack = 0;
    set_main_callback();
    wait_vsync();
    wait_vsync();
    gbCrtOnFlag = 1;
    gbCrtBCol_R = 0;
    gbCrtBCol_G = 0;
    gbCrtBCol_B = 0;
}
