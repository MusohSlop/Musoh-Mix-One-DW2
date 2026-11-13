/* stage_init.c: init_stage_fog */
typedef struct FogInfo {
    int enable;         /* 0x00 */
    float alpha;        /* 0x04 */
    float near_z;       /* 0x08 */
    float far_z;        /* 0x0c */
    float base;         /* 0x10 */
    float scale;        /* 0x14 */
} FogInfo;

typedef struct MainData {
    unsigned char pad0[0x3e90];
    unsigned char character;    /* 0x3e90 */
    unsigned char stage;        /* 0x3e91 */
} MainData;

extern FogInfo Fog_inf;
extern MainData maindata;

void init_stage_fog(void)
{
    Fog_inf.near_z = 4000.0f;
    Fog_inf.far_z = 5000.0f;
    Fog_inf.base = 255.0f;
    Fog_inf.scale = 0;
    Fog_inf.alpha = 255.0f;
    Fog_inf.enable = 0;
    if (maindata.stage == 3) {
        Fog_inf.near_z = 3500.0f;
    } else if (maindata.stage == 4 || maindata.stage == 6 || maindata.stage == 7 || maindata.stage == 2) {
        Fog_inf.near_z = 2500.0f;
    }
}
