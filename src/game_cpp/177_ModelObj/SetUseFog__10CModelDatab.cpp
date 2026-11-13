/* ModelObj.cpp: CModelData::SetUseFog. Layouts in include/177_ModelObj.h. */
#include "177_ModelObj.h"

struct GifTag { unsigned int nloop; unsigned pad:15, prim:10, rest:7; };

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
