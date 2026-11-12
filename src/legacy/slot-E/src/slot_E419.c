typedef struct { char pad[36]; char *stage; } PlayerData;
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
