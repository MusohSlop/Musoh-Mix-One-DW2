/* ModelObj.cpp: CLightModelObj envelope packet allocation. */
#include "177_ModelObj.h"
extern "C" void *memalign(unsigned, unsigned);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memset(void *, int, __SIZE_TYPE__);
#else
extern "C" void *memset(void *, int, unsigned);
#endif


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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    /* PC (64-bit): the packet word converts to its pointer first (include/177_ModelObj.h) */
    const SEnvelopePacketHeader *packet = (const SEnvelopePacketHeader *)(unsigned int *)source->packet;
#else
    const SEnvelopePacketHeader *packet = (const SEnvelopePacketHeader *)source->packet;
#endif
    env->count = packet->streamTagLow & 0x7fff;
    int words = env->count * 6;
    int padding = 4 - ((words + 2) & 3);
    if (padding == 4) padding = 0;
    int overheadWords = padding + 2;
    env->qwc = (unsigned int)(words + overheadWords) >> 2;
    // The file vertex references follow the primitive packet.
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    env->vertices = (unsigned int *)((UI80 *)(unsigned int *)source->packet + source->qwc);
#else
    env->vertices = (unsigned int *)((UI80 *)source->packet + source->qwc);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: this frame's vertices from word 1, handed to the natives by name (dw2_scene_stream in the AddChunks): no
       UNPACK before them, no MSCNT after */
    for (int buffer = 0; buffer < 2; buffer++) {
        env->packets[buffer] = (unsigned int *)memalign(16, env->qwc * 16);
        if (!env->packets[buffer]) return false;
    }
#else
    for (int buffer = 0; buffer < 2;) {
        unsigned int unpackV3_32 = 0x68000000;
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
#endif
    return true;
}

/* FAKEMATCH: the original is a plain `delete[] envPrimTable; envPrimTable = new CEnvelopePrim[count];`
   from a front end whose array cookie is 16 bytes. The 990721 front end uses an 8-byte cookie, so the
   cookie, the reverse destructor loop (destructor called with __in_chrg 0, as the vector delete does,
   through its mangled name) and the construction loop are written out here. */
extern "C" void _$_Q214CLightModelObj13CEnvelopePrim(CLightModelObj::CEnvelopePrim *, int);

bool CLightModelObj::InitEnvelope()
{
    if (envPrimTable) {
        CEnvelopePrim *e = envPrimTable + ((int *)envPrimTable)[-4];
        while (envPrimTable != e) {
            --e;
            _$_Q214CLightModelObj13CEnvelopePrim(e, 0);
        }
        operator delete[]((char *)envPrimTable - 16);
    }
    envPrimTable = 0;
    int count = model->envelopeCount;
    if (count) {
        int *cookie = (int *)operator new[](count * sizeof(CEnvelopePrim) + 16);
        CEnvelopePrim *table = (CEnvelopePrim *)(cookie + 4);
        *cookie = count;
        {
            CEnvelopePrim *e = table;
            int k = count - 1;
            for (; k != -1; k--) {
                memset(e, 0, sizeof(*e));
                e++;
            }
        }
        envPrimTable = table;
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
