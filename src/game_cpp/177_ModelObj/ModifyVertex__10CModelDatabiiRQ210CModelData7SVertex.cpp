/* ModelObj.cpp: read or replace one vertex in the VIF primitive streams. */
#include "177_ModelObj.h"
extern "C" void *memcpy(void *, const void *, unsigned);
struct SVertexPacketHeader {
    unsigned int command;
    unsigned int count : 15;
    unsigned int control : 17;
    unsigned int stream_header[4];
};

void CModelData::ModifyVertex(bool read, int primitive, int vertex, SVertex &value)
{
    SPrimData *prim = &prims[primitive];
    const SVertexPacketHeader *header = reinterpret_cast<const SVertexPacketHeader *>(prim->packet);
    int count = header->count;
    unsigned char *p = reinterpret_cast<unsigned char *>(prim->packet) + sizeof(*header);
    float *uv = (float *)(p + vertex * 8);
    unsigned char *color = 0;
    p += count * sizeof(float[2]) + 4;
    if ((prim->state.fields.flags >> 4) & 1) goto skipColor;
    {
        color = p + vertex * 4;
        p += count * sizeof(unsigned int) + 4;
    }
skipColor:
    float *position = 0, *normal = 0;
    if ((prim->state.fields.flags >> 3) & 1) goto transfer;
    {
        int normalOffset;
        if ((prim->state.fields.flags >> 1) & 1) {
            position = (float *)(p + vertex * 16);
            normalOffset = vertex * 12;
            p += count * sizeof(float[4]);
            p += 4;
        } else {
            normalOffset = vertex * 12;
            position = (float *)(p + normalOffset);
            p += count * 12;
        }
        normal = (float *)(p + normalOffset);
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
