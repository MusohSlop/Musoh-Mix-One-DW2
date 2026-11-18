/* Fog sprite packet and alpha update. */
#include "029_effect.h"

extern void SHEET_VERTEXsetAlpha(SheetVertexList *, int, unsigned int);
extern void SHEET_VERTEXsetSTQ(Sheet *, SheetVertexList *, int, float);

enum { FogAlpha = 3, FogFadeCount = 7 };

#define PACKET_QWORDS(data) (sizeof(data) / sizeof(u128))

void DrawFogSheet(Sheet *sheet, int frame)
{
    SheetPacket *packet = &sheet->packet[frame];
    sceVif1Packet *base_vif = gVif1Packet;
    sceVif1Packet *vif = base_vif + frame;
    SheetVertexList *vertices = &packet->body;
    unsigned short alpha;
    unsigned int final_alpha;
    SheetClamp *clamp;
    int i;

    alpha = sheet->state[FogFadeCount];
    final_alpha = (alpha >>= 2) < sheet->state[FogAlpha] ? alpha : sheet->state[FogAlpha];
    i = 0;
    clamp = &sheet->clamp;
    do {
        SHEET_VERTEXsetAlpha(vertices, i, (unsigned short)final_alpha);
        SHEET_VERTEXsetSTQ(sheet, vertices, i, 1.0f);
    } while (++i < (int)(sizeof(vertices->vertex) / sizeof(vertices->vertex[0])));
    sceVif1PkRef(vif, SheetAlphaADD2, PACKET_QWORDS(SheetAlphaADD2), 0, 0, 0);
    sceVif1PkRef(vif, TestReg, PACKET_QWORDS(TestReg), 0, 0, 0);
    sceVif1PkRef(vif, clamp, PACKET_QWORDS(*clamp), 0, 0, 0);
    sceVif1PkRef(vif, EffDimxReg, PACKET_QWORDS(EffDimxReg), 0, 0, 0);
    sceVif1PkRef(vif, Tex1RegOn, PACKET_QWORDS(Tex1RegOn), 0, 0, 0);
    sceVif1PkRef(vif, packet, PACKET_QWORDS(*packet), 0, 0, 0);
}
