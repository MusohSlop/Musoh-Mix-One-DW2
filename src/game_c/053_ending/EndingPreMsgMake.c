#include "053_ending.h"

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
