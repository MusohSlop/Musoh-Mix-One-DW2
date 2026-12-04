#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the weather sheet, a sheet-list object (include/dw2_listobj.h): the list node's pointers named, its data 16-aligned at 0x20 on x86-64 */
typedef struct {char pad[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_pad10[0x1ee];unsigned short intensity,state,type;char pad1[76];float brightness;} Environment;
#else
typedef struct {char pad[510];unsigned short intensity,state,type;char pad1[76];float brightness;} Environment;
#endif
extern unsigned char _byStgEfctWindMode,_byStgEfctFireMode;
extern char gPlayerData[];
extern int rand(void),g_GetWeatherType(void*);
extern void _InitAllSnow(Environment*),_InitAllRain(Environment*),_InitAllHeavyRain(Environment*),_InitAllWind(Environment*);
void _ChangeWeather(Environment *env) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 int weather=g_GetWeatherType(*(char**)(gPlayerData+(__SIZEOF_POINTER__ == 8 ? 40 : 36))+(__SIZEOF_POINTER__ == 8 ? 0x180 : 336));
#else
 int weather=g_GetWeatherType(*(char**)(gPlayerData+36)+336);
#endif
 if(!env->state) {
  switch(weather) {
  case 1:_InitAllSnow(env);break;
  case 2:_InitAllRain(env);break;
  case 3:_InitAllHeavyRain(env);break;
  case 6:if(_byStgEfctWindMode)_InitAllWind(env);break;
  case 7:if(_byStgEfctFireMode) {
   int immediate=_byStgEfctFireMode==2;
   if(immediate)_byStgEfctFireMode=1;
   env->type=5;env->state=1;
   if(immediate)env->intensity=60;else env->intensity=0;
   env->brightness=rand()*0.0000000004656612873077392578125f;
  }break;
  }
 } else {
  switch(env->type) {
  case 0:if(weather==1)env->state=1;else env->state=3;break;
  case 1:case 2:if(weather==2)env->state=1;else env->state=3;break;
  case 3:if(weather==3)env->state=1;else env->state=3;break;
  case 4:if(weather==6)env->state=1;else env->state=3;
   if(!_byStgEfctWindMode){env->intensity=0;env->state=3;}break;
  case 5:if(weather==7)env->state=1;else env->state=3;
   if(!_byStgEfctFireMode){env->intensity=0;env->state=3;}break;
  }
 }
}
