/* ModelObj.cpp: CModelData::SetUseFog. Layouts in include/177_ModelObj.h. */
#include "177_ModelObj.h"

struct GifTag {
    unsigned int tag_low;
    unsigned int reserved : 14;
    unsigned int pre : 1;
    unsigned int prim : 10;
    unsigned int fix : 1;
    unsigned int format : 2;
    unsigned int count : 4;
};

void CModelData::SetUseFog(bool b)
{
    useFog = b;
    if (b) {
        int i = 0;
        if (i < GetPrimCount()) {
            SPrimData *prim = prims;
            do {
                GifTag *tag = (GifTag *)(prim->packet + 1);
                tag->prim |= 0x20;
                prim++;
            } while (++i < GetPrimCount());
        }
    } else {
        int i = 0;
        if (i < GetPrimCount()) {
            SPrimData *prim = prims;
            do {
                /* Clear PRIM bit 5 (word bit 20) by hand: keep the bits outside the ten-bit PRIM field,
                   then OR the field back with 0x20 cleared (0x3df). */
                unsigned int *tag = prim->packet + 1;
                tag[1] = (tag[1] & 0xFE007FFF) | (((tag[1] >> 15) & 0x3df) << 15);
                prim++;
            } while (++i < GetPrimCount());
        }
    }
}
