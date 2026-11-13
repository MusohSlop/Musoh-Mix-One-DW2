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

typedef struct PlayerModel {
    char pad0[336];
    float position[4];
} PlayerModel;

typedef struct PlayerData {
    char pad0[36];
    PlayerModel *model;
} PlayerData;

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
