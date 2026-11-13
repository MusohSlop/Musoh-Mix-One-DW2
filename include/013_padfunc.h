#ifndef DW2_013_PADFUNC_H
#define DW2_013_PADFUNC_H
/* padfunc.c: libpad2 ports, analog values, repeat counters and actuator scripts. */

typedef struct PadActuator {
    int active;
    unsigned int duration;
    unsigned int start;         /* g_ui32PadVTimer when the step began */
    unsigned int unused;
    unsigned char *data;        /* level/duration script */
} PadActuator;

typedef struct PadInfo {
    unsigned int pad0;
    unsigned int initialized;
    unsigned int pad1[2];
    unsigned int count;         /* actuators */
    unsigned char pad2[10];
    unsigned char direct[6];    /* 0x1e: scePadSetActDirect levels */
    PadActuator act[2];         /* 0x24 */
} PadInfo;

extern PadInfo g_aPadInfo[2];
extern unsigned int g_ui32PadVTimer;
extern int scePadSetActDirect(int port, int slot, const unsigned char *data);

#endif
