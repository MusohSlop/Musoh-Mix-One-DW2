#include "044_kanji.h"

extern unsigned char ToUpper(unsigned char c);

unsigned int KPutsStrLen(char *text)
{
    const signed char *scan = (const signed char *)text;
    unsigned int count = 0;
    signed char c;

    while (*scan != 0) {
        c = *scan;
        /* Both lead-byte ranges consume two bytes for one glyph. */
        if ((c < 0 && (unsigned char)c < 0xa0) || (unsigned char)(c + 0x20) < 0x1d) {
            scan++;
            count++;
        } else if (c == 0x1b) {
            unsigned char code = ToUpper((unsigned char)scan[1]);
            switch (code) {
            case 'B':
            case 'C':
            case 'F':
                scan += 2;
                break;
            }
        } else {
            count++;
        }
        scan++;
    }
    return count;
}
