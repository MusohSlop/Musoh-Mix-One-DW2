typedef unsigned int u32;
typedef unsigned long long u64;
u32 *AddChunk__Q22PU19SVifEnableAlphaEnv2PUiUc(void *self,u32 *p,unsigned char alpha)
{
    *(u64 *)((char *)self+0x30)=((u64)alpha<<4)|0x7100d;
    __builtin_memcpy(p,self,80);
    return p+20;
}
