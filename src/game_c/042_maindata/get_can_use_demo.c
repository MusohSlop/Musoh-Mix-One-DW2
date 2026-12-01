#include "042_maindata.h"

extern unsigned char demo_use_stage_table[8];
typedef struct DemoRoster {
    unsigned char count;
    unsigned char characters[9];
} DemoRoster;

extern DemoRoster demo_use_pc_stage[8];
extern unsigned char demo_use_pc_table[8][10];
extern unsigned char char_homeland[28];
extern unsigned char stage_homeland[8][6];
extern int calc_reset_stage_demo_table(void);
extern void srand(unsigned int seed);

static __inline__ int random_index(int n)
{
    if (n > 0)
        return rand() % n;
    return 0;
}

void get_can_use_demo(int *character, int *stage_out, int *homeland)
{
    int i, j, n, pick, stage, count, home;
    unsigned char chara;

    chara = 0;
    stage = 0;
    /* EE timer 1 COUNT is a memory-mapped hardware register. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* PC: the timer's count from the port (port/src/platform.c) */
        extern unsigned int dw2_timer_count(void);
        srand(dw2_timer_count());
    }
#else
    srand(*(volatile int *)0x10000800);
#endif
    n = calc_reset_stage_demo_table();
    pick = random_index(n);
    n = 0;
    for (i = 0; i < 8; i++) {
        if (!demo_use_stage_table[i]) {
            if (n == pick) {
                stage = i;
                demo_use_stage_table[i] = 1;
                break;
            }
            n++;
        }
    }
    count = 0;
    for (j = 0; j < demo_use_pc_stage[stage].count; j++) {
        if (!demo_use_pc_table[stage][j]) {
            count++;
        }
    }
    if (count == 0) {
        for (j = count; j < demo_use_pc_stage[stage].count; j++) {
            demo_use_pc_table[stage][j] = 0;
            count++;
        }
    }
    n = count;
    pick = random_index(n);
    n = 0;
    for (i = 0; i < demo_use_pc_stage[stage].count; i++) {
        if (!demo_use_pc_table[stage][i] && i != 4) {
            if (n == pick) {
                demo_use_pc_table[stage][i] = 1;
                chara = demo_use_pc_stage[stage].characters[i];
            }
            n++;
        }
    }
    home = stage_homeland[stage][char_homeland[chara]];
    *character = chara;
    *stage_out = stage;
    if (home == 2) {
        home = 0;
    }
    *homeland = home;
}
