#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char pad[32]; void *dw2_p20; char *stage; } PlayerData;
#else
typedef struct { char pad[36]; char *stage; } PlayerData;
#endif
extern PlayerData gPlayerData;
extern unsigned char _byStgEfctWindMode, _byStgEfctFireMode;
extern int g_GetWeatherType(void *);
void g_InitStgEfctWind(void)
{
    _byStgEfctWindMode = g_GetWeatherType(gPlayerData.stage + 336) == 6 ? 2 : 1;
}
void g_InitStgEfctFire(void)
{
    _byStgEfctFireMode = g_GetWeatherType(gPlayerData.stage + 336) == 7 ? 2 : 1;
}
