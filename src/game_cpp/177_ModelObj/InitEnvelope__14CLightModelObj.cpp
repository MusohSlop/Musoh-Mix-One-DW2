/* ModelObj.cpp: CLightModelObj envelope packet allocation. */
#include "177_ModelObj.h"
extern "C" void *memalign(unsigned, unsigned);
extern "C" void *memset(void *, int, unsigned);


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
