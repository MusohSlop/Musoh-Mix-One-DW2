/* TIM palette transfer with native block and palette records. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define NULL 0
void FlushCache(int);
void SetDraw(int);
void WaitLoadImage(void);
void free(void *);
void *memcpy(void *, const void *, unsigned int);
void *pMalloc(unsigned int);
int sceGsExecLoadImage(void *, void *);
int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern s8 LoadImageEnv[];
typedef struct {
    u64 address;
    s32 width, height, psm;
    s32 reserved[3];
} Palette;
extern Palette *gulClutData;

typedef struct {
    u32 size;
    u16 x, y, width;
    s16 height;
} TimClutBlock;

u64 LoadClut0(TimClutBlock *arg0, u32 arg1, s16 arg2, s32 arg3) {
    s32 sp0;
    s32 sp4;
    s64 sp8;
    s16 temp_a4;
    s16 temp_a5_2;
    u64 temp_a1;
    s32 temp_a2;
    s32 temp_a5;
    s32 temp_s0;
    s32 temp_s4;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_s5;
    s32 var_v0;
    s64 temp_v1_3;
    s32 tile;
    void *temp_s2;
    void *temp_v0;
    Palette *temp_v0_3;
    Palette *temp_v1;
    void *var_s0;

    temp_a1 = arg1 & 7;
    var_s5 = 0;
    sp0 = arg0->height;
    temp_s0 = arg0->size;
    switch (temp_a1) {
    case 0: var_s5 = 1; break;
    case 1: var_s5 = 16; break;
    }
    temp_s0 -= 12;
    sp8 = (s64) arg2 << 0x30;
    sp4 = arg3 << 5;
    temp_v0 = pMalloc(temp_s0);
    memcpy(temp_v0, arg0 + 1, temp_s0);
    temp_s2 = pMalloc(0x20);
    var_a1 = 0;
    if (sp0 > 0) {
        do {
            temp_a2 = (arg3 + var_a1) << 5;
            tile = 0;
            temp_v0_2 = ((Palette *)(temp_a2 + (u8 *)gulClutData))->width;
            temp_v1_2 = (temp_v0_2 + 63) / 64;
            if (var_s5 != 0) {
                temp_s4 = (temp_v1_2 & 0xFFFF) << 0x10;
                var_s0 = temp_v0 + (var_a1 * (var_s5 * 2) * 0x10);
                do {
                    M2C_FIELD(temp_s2, s64 *, 0) = (s64) M2C_FIELD(var_s0, s64 *, 0);
                    temp_a5 = tile / 2;
                    M2C_FIELD(temp_s2, s64 *, 8) = (s64) M2C_FIELD(var_s0, s64 *, 8);
                    temp_a5_2 = temp_a5 * 2;
                    temp_a4 = (tile - (temp_a5 * 2)) * 8;
                    tile += 1;
                    M2C_FIELD(temp_s2, s64 *, 0x10) = (s64) M2C_FIELD(var_s0, s64 *, 0x10);
                    temp_v1_3 = M2C_FIELD(var_s0, s64 *, 0x18);
                    var_s0 += 0x20;
                    M2C_FIELD(temp_s2, s64 *, 0x18) = temp_v1_3;
                    temp_v0_3 = (Palette *)(temp_a2 + (u8 *)gulClutData);
                    sceGsSetDefLoadImage(LoadImageEnv, (s16) (((u64) temp_v0_3->address >> 6) & 0xFFFF), temp_s4 >> 0x10, (s16)temp_v0_3->psm, temp_a4, temp_a5_2, 8, 2);
                    FlushCache(0);
                    SetDraw(0);
                    sceGsExecLoadImage(LoadImageEnv, temp_s2);
                    WaitLoadImage();
                    SetDraw(1);
                } while (tile < var_s5);
            }
            var_a1 += 1;
        } while (var_a1 < sp0);
    }
    free(temp_s2);
    free(temp_v0);
    temp_v1 = (Palette *)(sp4 + (u8 *)gulClutData);
    return (((u64) temp_v1->address >> 6) << 0x25) | (0x8000ULL << 0x30) | ((sp8 << 8) | ((s64) temp_v1->psm << 0x33));
}
