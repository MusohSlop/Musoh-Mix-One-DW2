/* Terrain-height draft. Complete vector outputs and coordinate snapshots follow
 * the three FTOI conversions in the original function. */
#define NULL 0
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef unsigned int s128 __attribute__((mode(TI)));
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

s32 GetHeightCobj(s32, s32, M2C_UNK *, void *, f32 *); /* extern */
f32 GetHeightFobj(s32, s32, f32 *, void *, s32);    /* extern */
void sceVu0FTOI0Vector(s32 *, f32 *);            /* extern */
void sceVu0ITOF0Vector(f32 *, s32 *);            /* extern */
void sceVu0Normalize(f32 *, f32 *);            /* extern */
void sceVu0OuterProduct(void *, f32 *, f32 *);   /* extern */
void sceVu0ScaleVector(f32 *, f32 *, f32);       /* extern */
extern unsigned char *Stg_basep;

f32 get_height2(f32 *arg0, void *arg1, s32 *arg2, s32 arg3) {
    f32 sp[4] __attribute__((aligned(16)));
    f32 edge[4] __attribute__((aligned(16)));
    s32 coordinate[4] __attribute__((aligned(16)));
    f32 sp30[4] __attribute__((aligned(16)));
    int world_x, world_z, tile_z, cell_x, cell_z;
    s32 sp40;
    s32 sp44;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    s32 temp_v0;
    s32 temp_v0_2;
    void *temp_s1;
    void *temp_s3;

    M2C_FIELD(arg1, f32 *, 0) = 0.0f;
    M2C_FIELD(arg1, f32 *, 4) = -1.0f;
    M2C_FIELD(arg1, f32 *, 8) = 0.0f;
    sp40 = arg3;
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    var_f0 = M2C_FIELD(arg1, f32 *, 0);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0);
    if (var_f0 <= temp_f2) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 8);
        if (var_f0 <= temp_f1) {
            if ((temp_f2 <= 80000.0f) && (temp_f1 <= 80000.0f)) {
                sceVu0ScaleVector(sp, arg0, 0.002f);
                sceVu0ScaleVector(&edge[0], arg0, 0.0002f);
                sceVu0FTOI0Vector(coordinate, arg0);
                world_x = coordinate[0];
                world_z = coordinate[2];
                sceVu0FTOI0Vector(&coordinate[0], sp);
                sp44 = coordinate[0];
                tile_z = coordinate[2];
                sceVu0FTOI0Vector(coordinate, edge);
                cell_x = coordinate[0];
                cell_z = coordinate[2];
                temp_s1 = Stg_basep;
                temp_s1 += (sp44 + tile_z * 0xA1) * 0x18;
                if (arg2 != NULL) {
                    temp_v0 = GetHeightCobj(cell_x, cell_z, sp30, arg1, arg0);
                    if (temp_v0 != 0) {
                        *arg2 = temp_v0;
                        return sp30[1];
                    }
                    *arg2 = 0;
                }
                {
                    if (!(M2C_FIELD(temp_s1, u16 *, 0x16) & 7)) {
                        var_f0 = GetHeightFobj(cell_x, cell_z, arg0, arg1, sp40);
                    } else {
                        temp_v0_2 = sp44 * 0x1F4;
                        temp_s3 = temp_s1 + 0xF18;
                        world_x = world_x - temp_v0_2;
                        coordinate[0] = temp_v0_2;
                        world_z = world_z - tile_z * 0x1F4;
                        coordinate[2] = tile_z * 0x1F4;
                        sceVu0ITOF0Vector(sp, &coordinate[0]);
                        world_x -= 500;
                        var_f21 = sp[0];
                        sp[3] = 1.0f;
                        var_f20 = sp[2];
                        edge[3] = 1.0f;
                        if (((-world_z * -0x1F4) + (world_x * 0x1F4)) <= 0) {
                            sp[0] = 500.0f;
                            sp[2] = 0.0f;
                            edge[0] = 0.0f;
                            sp[1] = M2C_FIELD(temp_s1, f32 *, 0x24) - M2C_FIELD(temp_s1, f32 *, 0xC);
                            edge[2] = 500.0f;
                            edge[1] = M2C_FIELD(temp_s3, f32 *, 0xC) - M2C_FIELD(temp_s1, f32 *, 0xC);
                            var_f22 = M2C_FIELD(temp_s1, f32 *, 0xC);
                        } else {
                            sp[0] = -500.0f;
                            var_f20 += 500.0f;
                            var_f21 += 500.0f;
                            sp[2] = 0.0f;
                            edge[0] = 0.0f;
                            sp[1] = M2C_FIELD(temp_s3, f32 *, 0xC) - M2C_FIELD(temp_s3, f32 *, 0x24);
                            edge[2] = -500.0f;
                            edge[1] = M2C_FIELD(temp_s1, f32 *, 0x24) - M2C_FIELD(temp_s3, f32 *, 0x24);
                            var_f22 = M2C_FIELD(temp_s3, f32 *, 0x24);
                        }
                        sceVu0OuterProduct(arg1, sp, &edge[0]);
                        sceVu0Normalize(arg1, arg1);
                        temp_f4 = M2C_FIELD(arg1, f32 *, 4);
                        var_f21 = (M2C_FIELD(arg1, f32 *, 0) * (var_f21 - M2C_FIELD(arg0, f32 *, 0))) / temp_f4;
                        var_f20 = (M2C_FIELD(arg1, f32 *, 8) * (var_f20 - M2C_FIELD(arg0, f32 *, 8))) / temp_f4;
                        var_f0 = var_f21 + var_f22 + var_f20;
                    }
                }
            }
        }
    }
    return var_f0;
}
