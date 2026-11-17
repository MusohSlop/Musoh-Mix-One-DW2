/* Fog sprite packet and alpha update. */
#include "029_effect.h"

extern void SHEET_VERTEXsetAlpha(SheetVertexList *, int, unsigned int);
extern void SHEET_VERTEXsetSTQ(Sheet *, SheetVertexList *, int, float);

enum { FogAlpha = 3, FogFadeCount = 7 };

void DrawFogSheet(Sheet *sheet, int frame)
{
    SheetPacket *packet = &sheet->packet[frame];
    sceVif1Packet *vif = &gVif1Packet[frame];
    SheetVertexList *vertices = &packet->body;
    unsigned short alpha = sheet->state[FogFadeCount] >> 2;
    unsigned short final_alpha;
    SheetClamp *clamp;
    int i;

    final_alpha = alpha < sheet->state[FogAlpha] ? alpha : sheet->state[FogAlpha];
    i = 0;
    clamp = &sheet->clamp;
    do {
        SHEET_VERTEXsetAlpha(vertices, i, final_alpha);
        SHEET_VERTEXsetSTQ(sheet, vertices, i, 1.0f);
    } while (++i < 4);
    sceVif1PkRef(vif, SheetAlphaADD2, 6, 0, 0, 0);
    sceVif1PkRef(vif, TestReg, 3, 0, 0, 0);
    sceVif1PkRef(vif, clamp, 3, 0, 0, 0);
    sceVif1PkRef(vif, EffDimxReg, 3, 0, 0, 0);
    sceVif1PkRef(vif, Tex1RegOn, 3, 0, 0, 0);
    sceVif1PkRef(vif, packet, 9, 0, 0, 0);
}
