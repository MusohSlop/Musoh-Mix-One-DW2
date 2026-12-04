/* ModelObj.cpp: read or replace one vertex in the VIF primitive streams. */
#include "177_ModelObj.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
extern "C" void *memcpy(void *, const void *, unsigned);
#endif
struct SVertexPacketHeader {
    unsigned int command;
    unsigned int count : 15;
    unsigned int control : 17;
    unsigned int stream_header[4];
};

void CModelData::ModifyVertex(bool read, int primitive, int vertex, SVertex &value)
{
    SPrimData *prim = &prims[primitive];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    /* PC (64-bit): the packet word converts to its pointer first (include/177_ModelObj.h) */
    const SVertexPacketHeader *header = reinterpret_cast<const SVertexPacketHeader *>((unsigned int *)prim->packet);
#else
    const SVertexPacketHeader *header = reinterpret_cast<const SVertexPacketHeader *>(prim->packet);
#endif
    unsigned flags = prim->state.fields.flags;
    int count = header->count;
    int n = count;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    unsigned char *p = reinterpret_cast<unsigned char *>((unsigned int *)prim->packet) + sizeof(*header);
#else
    unsigned char *p = reinterpret_cast<unsigned char *>(prim->packet) + sizeof(*header);
#endif
    typedef float TexCoord[2];
    float *uv = reinterpret_cast<TexCoord *>(p)[vertex];
    unsigned char *color = 0;
    p += count * sizeof(TexCoord) + 4;
    if ((flags >> 4) & 1) goto skipColor;
    {
        typedef unsigned char Color[4];
        color = reinterpret_cast<Color *>(p)[vertex];
        p += count * sizeof(Color) + 4;
    }
skipColor:
    float *position = 0, *normal = 0;
    if ((flags >> 3) & 1) goto transfer;
    {
        if ((flags >> 1) & 1) {
            typedef float SkinnedPosition[4];
            position = reinterpret_cast<SkinnedPosition *>(p)[vertex];
            p += count * sizeof(float[4]);
            p += 4;
            normal = (float *)(p + vertex * 12);
        } else {
            typedef float PlainPosition[3];
            position = reinterpret_cast<PlainPosition *>(p)[vertex];
            p += n * 12;
            normal = (float *)(p + vertex * 12);
        }
    }
transfer:
    if (read) {
        memcpy(value.uv, uv, sizeof(value.uv));
        if (color) memcpy(value.color, color, sizeof(value.color));
        if (position) {
            if ((prim->state.fields.flags >> 1) & 1) memcpy(value.position, position, 16);
            else memcpy(value.position, position, 12);
        }
        if (normal) memcpy(value.normal, normal, 12);
    } else {
        memcpy(uv, value.uv, sizeof(value.uv));
        if (color) memcpy(color, value.color, sizeof(value.color));
        if (position) {
            if ((prim->state.fields.flags >> 1) & 1) memcpy(position, value.position, 16);
            else memcpy(position, value.position, 12);
        }
        if (normal) memcpy(normal, value.normal, 12);
    }
}
