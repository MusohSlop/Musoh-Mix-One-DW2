typedef unsigned long long u64;
typedef float Vector[4] __attribute__((aligned(16)));
extern unsigned int gGameModeSet;
extern void env_sound_set(int),PauseSePointEnv(void),PauseSeAreaEnv(void),kanji_not_disp(int),PushOfViewData(void),PopOfViewData(void),LoadClearColor(u64);
extern u64 StoreClearColor(void);
extern void get_light_vector(int,void*),get_light_color(int,void*),set_light_vector(int,void*),set_light_color(int,void*),GetAmbient(void*),SetAmbient(void*);
extern int g_Briefing(int);
void GameBriefingProc(void){Vector vectors[3],colors[3],ambient;u64 color;int i;env_sound_set(0);PauseSePointEnv();PauseSeAreaEnv();kanji_not_disp(1);PushOfViewData();color=StoreClearColor();for(i=0;i<3;i++){get_light_vector(i,vectors[i]);get_light_color(i,colors[i]);}GetAmbient(ambient);if(!g_Briefing(1))gGameModeSet|=0x200;LoadClearColor(color);for(i=0;i<3;i++){set_light_vector(i,vectors[i]);set_light_color(i,colors[i]);}SetAmbient(ambient);PopOfViewData();kanji_not_disp(0);env_sound_set(1);}
