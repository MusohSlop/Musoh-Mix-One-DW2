#ifndef DW2_060_BRIEFING_H
#define DW2_060_BRIEFING_H
/* briefing.c: pre-battle briefing screen. Only the fields used so far are named. */
typedef struct BriefingBuf {
    unsigned char pad0[0x62f0];
    float camera[4];            /* 0x62f0: distance, height, angle */
    float target[4];            /* 0x6300 */
    unsigned char pad6310[0x6618 - 0x6310];
    int mode6618;               /* 0x6618 */
    unsigned char pad661c[0x6628 - 0x661c];
    int stage6628;              /* 0x6628 */
    unsigned char pad662c[0x66a8 - 0x662c];
    int leader[2];              /* 0x66a8 */
    int player;                 /* 0x66b0 */
    unsigned char pad66b4[0x6720 - 0x66b4];
    int state[24];              /* 0x6720: per-general marker */
} BriefingBuf;

extern BriefingBuf *brbuf;

extern int check_on_game(int side, int general);
extern void SetCameraPos(float *position);
extern void SetCameraInt(float *target);
extern void SetView(void);
extern void make_stage_clip_matrix(void);
#endif
