/* ModelObj.cpp: CLightModelObj envelope packet allocation. */
#include "177_ModelObj.h"
extern "C" void *memalign(unsigned, unsigned);
extern "C" void *memset(void *, int, unsigned);


static inline bool CreateEnvelope(CLightModelObj::CEnvelopePrim *env, SPrimData *source)
{
    env->prim=source;
    env->count=source->packet[1]&0x7fff;
    unsigned int words=env->count*6;
    int padding=4-((words+2)&3);
    if(padding==4)padding=0;
    env->qwc=(unsigned)(words+(padding+2))>>2;
    env->vertices=source->packet+source->qwc*4;
    unsigned int unpack=0x68000000;
    for(int buffer=0;buffer<2;) {
        env->packets[buffer]=(unsigned int *)memalign(16,env->qwc*16);
        if(!env->packets[buffer])return false;
        unsigned int *p=env->packets[buffer];
        int nextBuffer=buffer+1;
        *p=(env->count*2+1)|unpack|((env->count<<17)|0x8000);
        p+=env->count*6+1;
        *p++=0x17000000;
        if(padding>0) {
            int remaining=padding;
            do { *p++=0; } while(--remaining);
        }
        buffer=nextBuffer;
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
