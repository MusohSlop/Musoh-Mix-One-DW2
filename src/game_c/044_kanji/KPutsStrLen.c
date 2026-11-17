#include "044_kanji.h"

extern unsigned char ToUpper(unsigned char c);

unsigned int KPutsStrLen(char *text)
{
    unsigned int count = 0;
    signed char c;

    while (*text != 0) {
        c = *text;
        if (c < 0 && (unsigned char)c < 0xa0) {
            text++;
            count++;
        } else if ((unsigned char)(c + 0x20) < 0x1d) {
            text++;
            count++;
        } else if (c == 0x1b) {
            int code = ToUpper((unsigned char)text[1]);
            switch (code) {
            case 'B':
            case 'C':
            case 'F':
                text += 2;
                break;
            }
        } else {
            count++;
        }
        text++;
    }
    return count;
}
