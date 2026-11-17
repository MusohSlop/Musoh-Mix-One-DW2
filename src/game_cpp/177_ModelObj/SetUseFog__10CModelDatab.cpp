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
        SPrimData *prim = prims;
        for (int i = 0; i < GetPrimCount(); i++, prim++) {
            GifTag *tag = (GifTag *)(prim->packet + 1);
            tag->prim |= 0x20;
        }
    } else {
        SPrimData *prim = prims;
        for (int i = 0; i < GetPrimCount(); i++, prim++) {
            GifTag *tag = (GifTag *)(prim->packet + 1);
            tag->prim &= ~0x20;
        }
    }
}
