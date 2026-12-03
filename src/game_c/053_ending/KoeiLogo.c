#include "053_ending.h"

extern u64 *gulTexData;
extern int g_bSoftReset;
extern void *sec_read(int sector, int count);
extern u64 load_tim_to_adr(void *tim, u64 address, int a2, int a3);
extern void free(void *);
extern void *memalign(unsigned int, unsigned int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *, int, __SIZE_TYPE__);
#else
extern void *memset(void *, int, unsigned int);
#endif
extern void KLMake(u64 left, u64 right);
extern void KLVifTrans(int frame);
extern void KPutsInitSub(void *packet, int kind);
extern int wait_vsync(void);
extern void kSndWrapFlush(int);

void KoeiLogo(void)
{
    void *data;
    u64 left, right;
    int alpha, frame, half;

    data = sec_read(ENDING_LOGO_SECTOR_LEFT, 211);
    left = load_tim_to_adr(data, gulTexData[12], 360, 0);
    free(data);
    data = sec_read(ENDING_LOGO_SECTOR_RIGHT, 211);
    right = load_tim_to_adr(data, gulTexData[48], 416, 0);
    free(data);
    klp = memalign(16, sizeof(KLPacket));
    memset(klp, 0, sizeof(KLPacket));
    KLMake(left, right);
    KPutsInitSub(klp->logo[0], 7);
    KPutsInitSub(klp->back[0], 1);
    KPutsInitSub(klp->logo[1], 7);
    KPutsInitSub(klp->back[1], 1);
    for (alpha = 0; alpha <= 128; alpha += 8) {
        frame = wait_vsync();
        for (half = 0; half < 2; half++)
            still_color((StillBody *)((char *)klp + (frame * 288 + 672) + half * 144), ((u64)alpha << 24) | 0x100808080ULL);
        KLVifTrans(frame);
        kSndWrapFlush(1);
    }
    for (alpha = 0; alpha < 300; alpha++) {
        frame = wait_vsync();
        if (g_bSoftReset)
            break;
        for (half = 0; half < 2; half++)
            still_color((StillBody *)((char *)klp + (frame * 288 + 672) + half * 144), 0x180808080ULL);
        KLVifTrans(frame);
        kSndWrapFlush(1);
    }
    for (alpha = 128; alpha >= 0; alpha -= 8) {
        frame = wait_vsync();
        for (half = 0; half < 2; half++)
            still_color((StillBody *)((char *)klp + (frame * 288 + 672) + half * 144), ((u64)alpha << 24) | 0x100808080ULL);
        KLVifTrans(frame);
        kSndWrapFlush(1);
    }
    wait_vsync();
    wait_vsync();
    free(klp);
}
