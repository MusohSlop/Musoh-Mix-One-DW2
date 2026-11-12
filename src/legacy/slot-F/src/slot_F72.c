typedef unsigned int u32;
u32 *PostsetChunk__8CBaseObjPUi(void *self,u32 *p)
{
    int n,k;
    (void)self;
    *p++=0x17000000;
    n=((int)p&15)>>2;
    if(n) {
        for(k=0;k<4-n;k++,p++) *p=0;
    }
    return p;
}
