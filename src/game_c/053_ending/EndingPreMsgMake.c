#include "053_ending.h"

#if DW2_REGION >= DW2_REGION_US
/* US: one message, then the kingdom part (Lu Bu's own for character 13) printed with the
   officer's name and how Lu Bu was beaten, then the summary. */
extern const char *e_jinbutsu_msg[28];
extern const char *e_parts_msg[4];
extern const char *e_ryofu_kill[2];
extern char *chara_name[256];
extern int KPrintf(char *dest, const char *format, ...);
extern void EndingPreMsgMake_Soukatsu(void);

void EndingPreMsgMake(void)
{
    unsigned lines;

    strcpy(ecp->text, "");
    lines = append_message_us(ecp->text, e_jinbutsu_msg[ecp->character]);
    pad_lines(ecp->text, 7 - ending_clamp(lines, 7) + 1);
    if (ecp->character == 13)
        KPrintf(ecp->buffer, e_parts_msg[3], chara_name[ecp->character], e_ryofu_kill[ecp->flag[0]]);
    else
        KPrintf(ecp->buffer, e_parts_msg[ecp->kingdom % 3], chara_name[ecp->character], e_ryofu_kill[ecp->flag[0]]);
    lines = append_message_us(ecp->text, ecp->buffer);
    pad_lines(ecp->text, 15 - ending_clamp(lines, 15) + 1);
    EndingPreMsgMake_Soukatsu();
}
#else
extern const char *e_jinbutsu_msg[28];
extern const char *e_jinbutsu2_msg[28];
extern void EndingPreMsgMake_Gi(void);
extern void EndingPreMsgMake_Go(void);
extern void EndingPreMsgMake_Shoku(void);
extern void EndingPreMsgMake_Soukatsu(void);

void EndingPreMsgMake(void)
{
    unsigned lines;

    strcpy(ecp->text, "");
    lines = append_message(ecp->text, e_jinbutsu_msg[ecp->character]);
    pad_lines(ecp->text, pline[ecp->kingdom][0] - ending_minimum(lines, pline[ecp->kingdom][0]) + 1);
    switch (ecp->kingdom) {
    case 0:
        EndingPreMsgMake_Gi();
        break;
    case 1:
        EndingPreMsgMake_Go();
        break;
    case 2:
        EndingPreMsgMake_Shoku();
        break;
    }
    EndingPreMsgMake_Soukatsu();
    lines = append_message(ecp->text, e_jinbutsu2_msg[ecp->character]);
    pad_lines(ecp->text, pline[ecp->kingdom][14] - ending_minimum(lines, pline[ecp->kingdom][14]) + 1);
}
#endif
