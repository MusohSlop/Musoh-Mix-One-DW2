/* GCC symbol-name binding only; no assembly instructions or bytes are emitted. */
extern unsigned int sound_batch[8] __asm__("batch.211");
extern void kesSndSdProcBatch(int,void *,int);
extern struct { unsigned short duration,unused; } gItemResultTime[3];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the battle unit's item flags and item timers where its 64-bit layout has them (0x218, 0x280: the unit's
   pointers, unit_algo_one.c; draw_model_vu1 reads the timers there) */
typedef struct {
    unsigned char prefix[__SIZEOF_POINTER__ == 8 ? 0x218 : 0x1e8];
    unsigned short flags;
    unsigned char pad[__SIZEOF_POINTER__ == 8 ? 0x66 : 0x56];
    struct { unsigned short remaining,total; } result[3];
} ItemStatus;
#else
typedef struct {
    unsigned char prefix[0x1e8];
    unsigned short flags;
    unsigned char pad[0x56];
    struct { unsigned short remaining,total; } result[3];
} ItemStatus;
#endif

void kSndWrapSetMasterVolume(int volume)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    void dw2_snd_master_volume(int volume);
    dw2_snd_master_volume(volume);    /* PC: the master volume itself, not libsd register writes (port/src/audio.c) */
#else
    volume &= 0x7fff;
    sound_batch[7] = volume;
    sound_batch[5] = volume;
    kesSndSdProcBatch(1,sound_batch,4);
#endif
}
void ItemResultSET_STATUS(int type,ItemStatus *actor)
{
    actor->result[type].remaining = gItemResultTime[type].duration;
    actor->result[type].total = gItemResultTime[type].duration;
    actor->flags |= 1 << (type+2);
}
