typedef unsigned int u32;
u32 *PostsetChunk__8CBaseObjPUi(void *self,u32 *p)
{
    int n,k;
    (void)self;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the plane's packet path (CPlaneObj2::AddChunkNormalPacket without the scene natives) is gone: nothing calls
       this; no MSCNT */
    (void)n;(void)k;
    return p;
#else
    *p++=0x17000000;
    n=((int)p&15)>>2;
#endif
    if(n) {
        for(k=0;k<4-n;k++,p++) *p=0;
    }
    return p;
}
