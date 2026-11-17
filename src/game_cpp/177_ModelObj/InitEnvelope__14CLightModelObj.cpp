/* ModelObj.cpp: CLightModelObj envelope packet allocation. */
#include "177_ModelObj.h"
extern "C" void *memalign(unsigned, unsigned);
extern "C" void *memset(void *, int, unsigned);

class CLightModelObj : public CBaseModelObj {
public:
    class CEnvelopePrim {
    public:
        SPrimData *prim;
        unsigned int *vertices;
        int count;
        unsigned int qwc;
        unsigned int *packets[2];
        CEnvelopePrim() { memset(this, 0, sizeof(*this)); }
        ~CEnvelopePrim();
        bool Create(SPrimData *source) {
            prim = source;
            count = source->packet[1] & 0x7fff;
            unsigned int words = count * 6;
            int padding = 4 - ((words + 2) & 3);
            if (padding == 4) padding = 0;
            qwc = (unsigned)(words + (padding + 2)) >> 2;
            vertices = source->packet + source->qwc * 4;
            unsigned int unpack = 0x68000000;
            for (int buffer = 0; buffer < 2; buffer++) {
                packets[buffer] = (unsigned int *)memalign(16, qwc * 16);
                if (!packets[buffer]) return false;
                unsigned int *p = packets[buffer];
                *p = (count * 2 + 1) | unpack | ((count << 17) | 0x8000);
                p += count * 6 + 1;
                *p++ = 0x17000000;
                for (int i=0; i<padding; i++) *p++ = 0;
            }
            return true;
        }
    };
    char pad124[0xc];
    CEnvelopePrim *envPrimTable;
    bool InitEnvelope();
};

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
                if (!env->Create(p)) return false;
                env++;
            }
        }
    }
    return true;
}
