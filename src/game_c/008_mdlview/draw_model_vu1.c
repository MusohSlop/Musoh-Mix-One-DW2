#include "frame_parity.h"
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* Model packet draft; ambient vectors use the original shared VU0 family. */
#include "ee_macros.h"
#include "230_libvifpk.h"
#include "region.h"
#if DW2_PAL
#define MDL_FRAME_MAX 1500 /* EU: 50 Hz (60 Hz 1800 x 5/6) */
#define MDL_FRAME_MAX_U 1500U
#else
#define MDL_FRAME_MAX 0x708
#define MDL_FRAME_MAX_U 0x708U
#endif
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the fields this unit reads by offset, at their x86-64 places: the display model's (include/
   008_mdlview.h), its unit's motion frame's (021_frame.h) and its unit's (unit_algo_one.c); the 32-bit offsets
   are the PS2's. (Each offset below names one field of one of the three: no two of them share an offset here.) */
#define DW2_DMV1(o) (__SIZEOF_POINTER__ == 4 ? (o) : (o) == 0x18 ? 0x28 : (o) == 0x1C ? 0x30 : (o) == 0x22 ? 0x3a \
    : (o) == 0x2C ? 0x44 : (o) == 0x21D4 ? 0x2238 : (o) == 0x21D8 ? 0x223c : (o) == 0x21DC ? 0x2240 \
    : (o) == 0x191 ? 0x1c1 : (o) == 0x198 ? 0x1c8 : (o) == 0x1C0 ? 0x1f8 \
    : (o) == 0x240 ? 0x280 : (o) == 0x244 ? 0x284 : (o) == 0x248 ? 0x288 : (o))
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + DW2_DMV1(offset)))
#else
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif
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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct MdlUnitPk { u8 pad0[8]; void *dw2_p8[2]; s8 *packet[2]; } MdlUnitPk;   /* PC: the packets at 0x18 on x86-64 */
#else
typedef struct MdlUnitPk { u8 pad0[0x10]; s8 *packet[2]; } MdlUnitPk;
#endif

void GetAmbient(float *);
void SetAmbient(float *);
void SetLightWithLocal(float (*normal_matrix)[4], float (*color_matrix)[4], float *position);
void sceVu0ScaleVector(float *, float *, float);
void set_stage_light(unsigned int flags, float *position, float *scale);
extern s32 gGameMode;
extern sceVif1Packet gVif1Packet[2];
extern float amb_item_atk[4], amb_item_def[4], amb_item_musou[4];
extern float scene_ambient[4];

void draw_model_vu1(void *arg0) {
    float sp[4] __attribute__((aligned(16)));
    float ambient[4] __attribute__((aligned(16)));
    float difference[4] __attribute__((aligned(16)));
    int timer;
    int period;
    int temp_v1;
    s16 temp_v1_2;
    s32 var_s1;
    s32 var_s1_2;
    s8 *temp_a0;
    s8 *temp_s4;
    sceVif1Packet *temp_s6;
    const MdlPacketHeader *header;
    const MdlPacketReference *reference;

    temp_v1 = M2C_FIELD(arg0, u16 *, 0x2C) + 1;
    temp_s4 = ((MdlUnitPk *)arg0)->packet[DW2_FRAME_PARITY];
    M2C_FIELD(arg0, u16 *, 0x2C) = (u16) temp_v1;
    if ((short)temp_v1 < 3) {
        ((MdlPacketWord *)temp_s4)[2].d[0] = M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C)->tag.command;
        ((MdlPacketWord *)temp_s4)[3].d[0] = 0x88;
        {
            u64 headerAddress = (u64)M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C)->tag.words[1];
            s64 packetAddress = (s64)(headerAddress & 0x7FFE0ULL);
            s32 blockOffset = M2C_FIELD(arg0, s16 *, 0x21D4) * 64;
            ((MdlPacketWord *)temp_s4)[13].w[1] = (s32)(packetAddress + blockOffset);
        }
        ((MdlPacketWord *)temp_s4)[13].w[3] = 0x80;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* (PC: the bones' UNPACK in quadword 4 not written: port/src/native_model.c reads the unit's quadwords by place) */
#else
        ((MdlPacketWord *)temp_s4)[4].w[3] = (s32) ((((M2C_FIELD(arg0, s16 *, 0x22) * 4) + 9) << 0x10) | 0x6C000004);
#endif
        ((MdlPacketWord *)temp_s4)[13].w[2] = (s32) M2C_FIELD(arg0, s16 *, 0x22);
    } else if ((short)temp_v1 >= MDL_FRAME_MAX) {
        M2C_FIELD(arg0, u16 *, 0x2C) = MDL_FRAME_MAX_U;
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
    temp_s6 = &gVif1Packet[DW2_FRAME_PARITY];
    GetAmbient(sp);
    /* NO ITEM GLOW (0x20f158): the colours of the attack, defence and Musou items are left out */
    if (MOD_PICK(NO_ITEM_GLOW, M2C_FIELD(arg0, s32 *, 0x21D8) != 0, 1)) {
        goto block_40;
    }
    temp_a0 = M2C_FIELD(arg0, void **, 8);
    if (M2C_FIELD(temp_a0, u8 *, 0x17) == 0) {
        if (!(gGameMode & 0x400)) {
            period = 32;
            ambient[0] = 0.0f;
            var_s1_2 = 0;
            ambient[1] = 0;
            ambient[2] = 0;
            ambient[3] = 0;
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u16 *, 0x198) & 4) {
                timer = M2C_FIELD(temp_a0, s16 *, 0x240);
                var_s1_2 = timer + 0x14;
                timer = (int)(float)((timer / 32) & 1 ? 32 - (timer & 0x1F) : timer & 0x1F);
                ee_vsub_xyzw(difference, amb_item_atk, sp);
                sceVu0ScaleVector(difference, difference, (float)timer / (float)period);
                ee_vadd_xyzw(ambient, ambient, difference);
            }
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u16 *, 0x198) & 8) {
                if (var_s1_2 <= 0) {
                    timer = M2C_FIELD(M2C_FIELD(arg0, void **, 8), s16 *, 0x244);
                    var_s1_2 = timer + 0x14;
                } else {
                    timer = var_s1_2;
                }
                timer = (int)(float)((timer / 32) & 1 ? 32 - (timer & 0x1F) : timer & 0x1F);
                ee_vsub_xyzw(difference, amb_item_def, sp);
                sceVu0ScaleVector(difference, difference, (float)timer / (float)period);
                ee_vadd_xyzw(ambient, ambient, difference);
            }
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u16 *, 0x198) & 0x10) {
                if (var_s1_2 <= 0) {
                    timer = M2C_FIELD(M2C_FIELD(arg0, void **, 8), s16 *, 0x248);
                } else {
                    timer = var_s1_2;
                }
                timer = (int)(float)((timer / 32) & 1 ? 32 - (timer & 0x1F) : timer & 0x1F);
                ee_vsub_xyzw(difference, amb_item_musou, sp);
                sceVu0ScaleVector(difference, difference, (float)timer / (float)period);
                ee_vadd_xyzw(ambient, ambient, difference);
            }
            ee_vadd_xyzw(ambient, ambient, sp);
            for (var_s1 = 0; var_s1 < 3; var_s1++) {
                if (ambient[var_s1] >= 256.0f) {
                    ambient[var_s1] = 254.72f;
                }
            }
            SetAmbient(ambient);
        }
    } else {
block_40:
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), f32 *, 0x1C0) > 0.0f) {
            SetAmbient(scene_ambient);
        }
    }
    if (!(gGameMode & 4) && ((gGameMode & 0x12) != 2)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        set_stage_light(M2C_FIELD(arg0, u32 *, 0x21DC), (float *)(M2C_FIELD(arg0, void **, 0x18) + (__SIZEOF_POINTER__ == 8 ? 0x180 : 0x150)), (float *)(arg0 + (__SIZEOF_POINTER__ == 8 ? 0x2170 : 0x2130)));
#else
        set_stage_light(M2C_FIELD(arg0, u32 *, 0x21DC), (float *)(M2C_FIELD(arg0, void **, 0x18) + 0x150), (float *)(arg0 + 0x2130));
#endif
    }
    var_s1 = 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    SetLightWithLocal((float (*)[4])(temp_s4 + 0x50), (float (*)[4])(temp_s4 + 0x90), (float *)(M2C_FIELD(arg0, void **, 0x18) + (__SIZEOF_POINTER__ == 8 ? 0x180 : 0x150)));
#else
    SetLightWithLocal((float (*)[4])(temp_s4 + 0x50), (float (*)[4])(temp_s4 + 0x90), (float *)(M2C_FIELD(arg0, void **, 0x18) + 0x150));
#endif
    SetAmbient(sp);
#if DW2_PLATFORM == DW2_PLATFORM_PC
    {   /* the skinned model drawn without the vector unit, when it can be (port/src/native_model.c) */
        extern int dw2_native_skinned(void *, const void *, const void *);
        if (dw2_native_skinned(temp_s6, temp_s4, M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C)))
            return;
    }
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* (a model the natives do not take is not drawn: there is no vector unit to send it to) */
    header = M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C);
#if DW2_PLATFORM == DW2_PLATFORM_PC
    {   /* development: DW2_MODELDUMP lists a model's packets (port/src/native_dev.c) */
        extern void dw2_dev_model(const void *, const void *, int);
        dw2_dev_model(header, temp_s4, (M2C_FIELD(arg0, s16 *, 0x22) * 4) + 0xE);
    }
#endif
    (void)reference;
#else
    sceVif1PkRef(temp_s6, (u_long128 *)temp_s4, (M2C_FIELD(arg0, s16 *, 0x22) * 4) + 0xE, 0, 0, 0);
    header = M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C);
#if DW2_PLATFORM == DW2_PLATFORM_PC
    {   /* development: DW2_MODELDUMP lists a model's packets (port/src/native_dev.c) */
        extern void dw2_dev_model(const void *, const void *, int);
        dw2_dev_model(header, temp_s4, (M2C_FIELD(arg0, s16 *, 0x22) * 4) + 0xE);
    }
#endif
    reference = header->references;
    if (header->ref_count != 0) {
        do {
            sceVif1PkRef(temp_s6, reference->data, reference->qwc, 0, 0, 0);
            var_s1 += 1;
            reference++;
        } while (var_s1 < M2C_FIELD(arg0, const MdlPacketHeader **, 0x1C)->ref_count);
    }
#endif
}
