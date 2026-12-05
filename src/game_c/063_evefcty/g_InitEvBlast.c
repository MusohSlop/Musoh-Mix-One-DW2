#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the list objects' x86-64 layout (include/dw2_listobj.h): the blast a cont-list object (its data
   16-aligned at 0x20, its callback at 0x80), the event robot's reference position (0x1b0) at 0x1f0 */
typedef struct EvBlast {
    char pad0[8];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned short counter;
    unsigned short mode;
    char pad1[12];
    float x;
    float y;
    float z;
    float scale;
    char pad2[52];
    char dw2_pad64[__SIZEOF_POINTER__ == 8 ? 12 : 0];
    void (*update)();
} EvBlast;

typedef struct EvRobot {
    char pad0[__SIZEOF_POINTER__ == 8 ? 504 : 440];
    float z;
} EvRobot;
#else
typedef struct EvBlast {
    char pad0[16];
    unsigned short counter;
    unsigned short mode;
    char pad1[12];
    float x;
    float y;
    float z;
    float scale;
    char pad2[52];
    void (*update)();
} EvBlast;

typedef struct EvRobot {
    char pad0[440];
    float z;
} EvRobot;
#endif

typedef struct PlayerModel {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char pad0[__SIZEOF_POINTER__ == 8 ? 0x180 : 336];   /* (64-bit: 021_frame.h Frame, pivot at 0x180) */
#else
    char pad0[336];
#endif
    float position[4];
} PlayerModel;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct PlayerData {
    char pad0[32]; void *dw2_p20;
    PlayerModel *model;
} PlayerData;
#else
typedef struct PlayerData {
    char pad0[36];
    PlayerModel *model;
} PlayerData;
#endif

extern EvRobot *EvrobLiveID[];
extern PlayerData gPlayerData;
extern unsigned char _byStgEfctWindMode;
extern EvBlast *getList(int kind);
extern void SetEvBlast();
extern int g_GetWeatherType(float *position);

void g_InitEvBlast(void)
{
    EvBlast *blast;
    float z;

    if (!EvrobLiveID[0]) {
        return;
    }
    blast = getList(4);
    if (blast) {
        blast->x = 51100.0f;
        z = EvrobLiveID[0]->z;
        blast->update = SetEvBlast;
        blast->scale = 1.0f;
        blast->mode = 0;
        blast->z = z;
        blast->counter = 0;
        blast->y = (z - 60000.0f) / -5000.0f * 1000.0f + -1750.0f - 150.0f;
        _byStgEfctWindMode = g_GetWeatherType(gPlayerData.model->position) == 6 ? 2 : 1;
    }
}
