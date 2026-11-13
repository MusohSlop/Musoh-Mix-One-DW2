#include "044_kanji.h"

extern int ToUpper(int c);

unsigned int KPutsStrLen(char *text)
{
    unsigned int count = 0;
    unsigned char c;

    while ((c = *text) != 0) {
        if ((signed char)c < 0 && c < 0xa0) {
            text++;
            count++;
        } else if ((unsigned char)(c + 0x20) < 0x1d) {
            text++;
            count++;
        } else if (c == 0x1b) {
            int code = ToUpper(text[1]);
            if (code >= 'B' && code < 'D')
                text += 2;
            else if (code == 'F')
                text += 2;
        } else {
            count++;
        }
        text++;
    }
    return count;
}
