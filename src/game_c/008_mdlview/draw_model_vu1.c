/* Model packet draft; ambient vectors use the original shared VU0 family. */
#include "ee_macros.h"
#include "230_libvifpk.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define NULL 0
#define M2C_UNK s32
typedef long long s128;

#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
/* VIF packets expose the same 16-byte word as GS doublewords and command words. */
typedef union MdlPacketWord { s64 d[2]; s32 w[4]; } MdlPacketWord;

typedef struct MdlPacketReference {
    u32 first_word;
    u32 qwc;
    u_long128 *data;
    u32 last_word;
} MdlPacketReference;

typedef struct MdlPacketHeader {
    union {
        s64 command;
        u32 words[2];
    } tag;
    u32 reserved;
    u32 ref_count;
    MdlPacketReference *references;
} MdlPacketHeader;

void GetAmbient(float *);
int fptosi(float);
void SetAmbient(float *);
void SetLightWithLocal(float (*normal_matrix)[4], float (*color_matrix)[4], float *position);
void sceVu0ScaleVector(float *, float *, float);
void set_stage_light(unsigned int flags, float *position, float *scale);
extern s32 gGameMode;
extern sceVif1Packet gVif1Packet[2];
extern float amb_item_atk[4], amb_item_def[4], amb_item_musou[4];
extern float scene_ambient[4];

static __inline__ void add_item_ambient(float *ambient, float *item, float *base, float *difference, int value, int period)
{
    ee_vsub_xyzw(difference, item, base);
    sceVu0ScaleVector(difference, difference, ee_div_s((float)value, (float)period));
    ee_vadd_xyzw(ambient, ambient, difference);
}

void draw_model_vu1(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    float sp[4] __attribute__((aligned(16)));
    float ambient[4] __attribute__((aligned(16)));
    float difference[4] __attribute__((aligned(16)));
    int converted;
    int period;
    f32 *var_v0_4;
    s32 temp_a0_2;
    int temp_v1;
    s16 temp_v1_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s1;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_s1_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 reference_index;
    s8 *temp_a0;
    s8 *temp_s4;
    sceVif1Packet *temp_s6;
    const MdlPacketHeader *header;
    float (*color_matrix)[4];
    const MdlPacketReference *reference;
    float (*normal_matrix)[4];

    var_a2 = arg2;
    var_a3 = arg3;
    var_a1 = arg1;
    temp_v1 = M2C_FIELD(arg0, u16 *, 0x2C) + 1;
    temp_s4 = M2C_FIELD((arg0 + (*(s32 *)0x70003FFC * 4)), void **, 0x10);
    M2C_FIELD(arg0, u16 *, 0x2C) = (u16) temp_v1;
    if ((short)temp_v1 < 3) {
        var_a1 = 0x6C000004;
        var_a2 = 0x80;
        var_a3 = 0x7FFE0;
        ((MdlPacketWord *)temp_s4)[2].d[0] = M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C)->tag.command;
        ((MdlPacketWord *)temp_s4)[3].d[0] = 0x88;
        {
            u64 headerAddress = (u64)M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C)->tag.words[1];
            s64 packetAddress = (s64)(headerAddress & 0x7FFE0ULL);
            s32 blockOffset = M2C_FIELD(arg0, s16 *, 0x21D4) * 64;
            ((MdlPacketWord *)temp_s4)[13].w[1] = (s32)(packetAddress + blockOffset);
        }
        ((MdlPacketWord *)temp_s4)[13].w[3] = 0x80;
        ((MdlPacketWord *)temp_s4)[4].w[3] = (s32) ((((M2C_FIELD(arg0, s16 *, 0x22) * 4) + 9) << 0x10) | 0x6C000004);
        ((MdlPacketWord *)temp_s4)[13].w[2] = (s32) M2C_FIELD(arg0, s16 *, 0x22);
    } else if ((short)temp_v1 >= 0x708) {
        M2C_FIELD(arg0, u16 *, 0x2C) = 0x708U;
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u8 *, 0x191) != 0) {
        temp_v1_2 = (s16) M2C_FIELD(arg0, u16 *, 0x2C);
        if (temp_v1_2 < 0x1E) {
            ((MdlPacketWord *)temp_s4)[3].d[0] = 0x44;
            ((MdlPacketWord *)temp_s4)[13].w[3] = (s32) ((s32) ((s16) M2C_FIELD(arg0, u16 *, 0x2C) << 7) / 30);
        } else if (temp_v1_2 == 0x1E) {
            ((MdlPacketWord *)temp_s4)[3].d[0] = 0x88;
            ((MdlPacketWord *)temp_s4)[13].w[3] = 0x80;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u8 *, 0x191) = 0U;
        }
    }
    temp_s6 = &gVif1Packet[*(s32 *)0x70003FFC];
    GetAmbient(sp);
    if (M2C_FIELD(arg0, s32 *, 0x21D8) != 0) {
        goto block_40;
    }
    temp_a0 = M2C_FIELD(arg0, void **, 8);
    if (M2C_FIELD(temp_a0, u8 *, 0x17) == 0) {
        if (!(gGameMode & 0x400)) {
            period = 32;
            ambient[0] = 0.0f;
            var_s1 = 0;
            ambient[1] = 0;
            ambient[2] = 0;
            ambient[3] = 0;
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u16 *, 0x198) & 4) {
                temp_a0_2 = M2C_FIELD(temp_a0, s16 *, 0x240);
                var_s1 = temp_a0_2 + 0x14;
                if ((temp_a0_2 / 32) & 1) {
                    var_v0 = 0x20 - (temp_a0_2 & 0x1F);
                } else {
                    var_v0 = temp_a0_2 & 0x1F;
                }
                converted = fptosi(var_v0);
                ee_vsub_xyzw(difference, amb_item_atk, sp);
                sceVu0ScaleVector(difference, difference, ee_div_s((float)converted, (float)period));
                ee_vadd_xyzw(ambient, ambient, difference);
            }
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u16 *, 0x198) & 8) {
                var_a0 = var_s1;
                if (var_s1 <= 0) {
                    var_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), s16 *, 0x244);
                    var_s1 = var_a0 + 0x14;
                }
                if ((var_a0 / 32) & 1) {
                    var_v0_2 = 0x20 - (var_a0 & 0x1F);
                } else {
                    var_v0_2 = var_a0 & 0x1F;
                }
                converted = fptosi(var_v0_2);
                ee_vsub_xyzw(difference, amb_item_def, sp);
                sceVu0ScaleVector(difference, difference, ee_div_s((float)converted, (float)period));
                ee_vadd_xyzw(ambient, ambient, difference);
            }
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u16 *, 0x198) & 0x10) {
                var_a0_2 = var_s1;
                if (var_s1 <= 0) {
                    var_a0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), s16 *, 0x248);
                }
                if ((var_a0_2 / 32) & 1) {
                    var_v0_3 = 0x20 - (var_a0_2 & 0x1F);
                } else {
                    var_v0_3 = var_a0_2 & 0x1F;
                }
                converted = fptosi(var_v0_3);
                ee_vsub_xyzw(difference, amb_item_musou, sp);
                sceVu0ScaleVector(difference, difference, ee_div_s((float)converted, (float)period));
                ee_vadd_xyzw(ambient, ambient, difference);
            }
            ee_vadd_xyzw(ambient, ambient, sp);
            var_s1 = 2;
            var_v0_4 = ambient;
            do {
                if (*var_v0_4 >= 256.0f) {
                    *var_v0_4 = 254.72f;
                }
                var_s1 -= 1;
                var_v0_4++;
            } while (var_s1 >= 0);
            SetAmbient(ambient);
        }
    } else {
block_40:
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), f32 *, 0x1C0) > 0.0f) {
            SetAmbient(scene_ambient);
        }
    }
    normal_matrix = (float (*)[4])(temp_s4 + 0x50);
    color_matrix = (float (*)[4])(temp_s4 + 0x90);
    if (!(gGameMode & 4) && ((gGameMode & 0x12) != 2)) {
        set_stage_light(M2C_FIELD(arg0, u32 *, 0x21DC), (float *)(M2C_FIELD(arg0, void **, 0x18) + 0x150), (float *)(arg0 + 0x2130));
    }
    var_s1 = 0;
    SetLightWithLocal((float (*)[4])(temp_s4 + 0x50), (float (*)[4])(temp_s4 + 0x90), (float *)(M2C_FIELD(arg0, void **, 0x18) + 0x150));
    SetAmbient(sp);
    sceVif1PkRef(temp_s6, (u_long128 *)temp_s4, (M2C_FIELD(arg0, s16 *, 0x22) * 4) + 0xE, 0, 0, 0);
    header = M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C);
    reference = header->references;
    if (header->ref_count != 0) {
        do {
            sceVif1PkRef(temp_s6, reference->data, reference->qwc, 0, 0, 0);
            var_s1 += 1;
            reference++;
        } while (var_s1 < M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C)->ref_count);
    }
}
