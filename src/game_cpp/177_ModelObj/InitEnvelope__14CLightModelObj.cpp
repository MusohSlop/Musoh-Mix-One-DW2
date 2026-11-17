/* ModelObj.cpp: CLightModelObj envelope packet allocation. */
#include "177_ModelObj.h"
extern "C" void *memalign(unsigned, unsigned);
extern "C" void *memset(void *, int, unsigned);


namespace {
struct SEnvelopePacketHeader {
    unsigned int command;
    unsigned int streamTagLow;
    unsigned int stream_header[4];
};
}

static inline bool CreateEnvelope(CLightModelObj::CEnvelopePrim *env, SPrimData *source)
{
    env->prim = source;
    const SEnvelopePacketHeader *packet = (const SEnvelopePacketHeader *)source->packet;
    env->count = packet->streamTagLow & 0x7fff;
    int words = env->count * 6;
    int padding = 4 - ((words + 2) & 3);
    if (padding == 4) padding = 0;
    int overheadWords = padding + 2;
    env->qwc = (unsigned int)(words + overheadWords) >> 2;
    // The file vertex references follow the primitive packet.
    env->vertices = (unsigned int *)((UI80 *)source->packet + source->qwc);
    unsigned int unpackV3_32 = 0x68000000;
    for (int buffer = 0; buffer < 2;) {
        env->packets[buffer] = (unsigned int *)memalign(16, env->qwc * 16);
        if (!env->packets[buffer]) return false;
        unsigned int *p = env->packets[buffer];
        int nextBuffer = buffer + 1;
        unsigned int vectors = env->count * 2;
        unsigned int destination = vectors + 1;
        unsigned int countAndTops = (vectors << 16) | 0x8000;
        *p = (destination | unpackV3_32) | countAndTops;
        p += env->count * 6 + 1;
        *p++ = 0x17000000; // MSCNT
        if (padding > 0) {
            int remaining = padding;
            do {
                *p++ = 0;
            } while (--remaining);
        }
        buffer = nextBuffer;
    }
    return true;
}

bool CLightModelObj::InitEnvelope()
{
    delete[] envPrimTable;
    envPrimTable = 0;
    int count = model->envelopeCount;
    if (count) {
        envPrimTable = new CEnvelopePrim[count];
        if (!envPrimTable) return false;
        SPrimData *p = model->prims;
        CEnvelopePrim *env = envPrimTable;
        for (int i=0; i<model->GetPrimCount(); i++,p++) {
            if ((p->state.fields.flags >> 3) & 1) {
                if (!CreateEnvelope(env,p)) return false;
                env++;
            }
        }
    }
    return true;
}
