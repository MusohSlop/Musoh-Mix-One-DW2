#include "044_kanji.h"

extern unsigned char ToUpper(unsigned char c);

unsigned int KPutsStrLen(char *text)
{
    const signed char *scan = (const signed char *)text;
    unsigned int count = 0;
    union {
        unsigned char byte;
        signed char character;
    } lead;

    while (*scan != 0) {
        lead.byte = *(const unsigned char *)scan;
        /* Both lead-byte ranges consume two bytes for one glyph. */
#if DW2_REGION < DW2_REGION_US
        if ((lead.character < 0 && lead.byte < 0xa0) || (unsigned char)(lead.byte + 0x20) < 0x1d) {
            scan++;
            count++;
        } else
#endif
        if (lead.character == 0x1b) {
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
