typedef unsigned int u32;
u32 *PostsetChunk__8CBaseObjPUi(void *self,u32 *p)
{
    int n,k;
    (void)self;
    *p++=0x17000000;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    n=((__INTPTR_TYPE__)p&15)>>2;
#else
    n=((int)p&15)>>2;
#endif
    if(n) {
        for(k=0;k<4-n;k++,p++) *p=0;
    }
    return p;
}
