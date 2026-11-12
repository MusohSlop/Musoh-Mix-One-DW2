#include "050_memcard.h"

void Mc2InitData(void)
{
    int i;
    Mc2Data.state = 0;
    Mc2Data.pending = 0;
    Mc2Data.retries = 0;
    Mc2Data.command = 0;
    Mc2Data.result = -10;
    Mc2Data.port = 0;
    Mc2Data.slot = 0;
    Mc2Data.type = 0;
    Mc2Data.free = 0;
    Mc2Data.formatted = 0;
    Mc2Data.handle = -1;
    Mc2Data.add_directory = 0;
    for (i = 0; i < 5; i++) {
        Mc2Data.first[i] = 0;
        Mc2Data.second[i] = 0;
    }
    Mc2Data.free_true = 0;
    Mc2Data.work = 0;
    Mc2Data.msg_prev = 26;
    Mc2Data.message = 0;
    Mc2Data.msg_text = 256;
    Mc2Data.msg_prev2 = 26;
    Mc2Data.message2 = 26;
    Mc2Data.msg_text2 = 256;
    Mc2Data.language = 0;
    Mc2Data.moji_size = 16;
    Mc2Data.win_x = 300;
    Mc2Data.win_y = 64;
    Mc2Data.win_w = 320;
    Mc2Data.win_h = 64;
    Mc2Data.inputx = 196;
    Mc2Data.inputy = 236;
}
