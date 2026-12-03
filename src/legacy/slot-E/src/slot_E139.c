typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct {
    u64 loops:15,eop:1,pad:30,pre:1,primitive:11,format:2,registers:4;
    u64 reg0:4,other_regs:60;
} GifTag;
typedef struct {u32 command,address,pad,vif;GifTag tag;u64 registers[14];} MenuPacket;
extern void FlushCache(int);
extern int SetAlphaEnv(void *,int,int,int,int);
void g_set_DefMenuEnv(MenuPacket *packet) {
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: no VIF quadword or GIF tag (the menus' recorders read the seven pairs after them) */
#else
    *(u128 *)&packet->tag=(u128){0};
    packet->command=0x11000000;packet->pad=0;packet->address=0;packet->vif=0x50000008;
    packet->tag.loops=7;packet->tag.eop=1;packet->tag.registers=1;packet->tag.reg0=14;
#endif
    packet->registers[0]=0x5000f;packet->registers[1]=72;
    packet->registers[2]=1;packet->registers[3]=21;
    SetAlphaEnv(&packet->registers[4],2,128,64,1);
    packet->registers[12]=0;packet->registers[13]=9;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
}
