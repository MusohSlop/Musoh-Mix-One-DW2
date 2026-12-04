#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene{void *vt;int state;};   /* PC (64-bit): the GCC 2.9 vtable pointer 8 bytes (CScene00: its state at 8) */
#else
struct Scene{int vt,state;};
#endif
extern int tick,loadIndex;
extern const void*openingInfo;
extern void *sceneData,*g_pArena;
extern char g_fileMain[40];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int SetupOpeningTexture__Fv(void),Open__Q22FU5CFilePCc(void*,const char*);extern unsigned char CreateLoadingRange__Fv(void);   /* as defined */
#else
extern int SetupOpeningTexture__Fv(void),Open__Q22FU5CFilePCc(void*,const char*),CreateLoadingRange__Fv(void);
#endif
extern void SelectUseData__FRC13_SOpeningInfo(const void*),SetFadeIn__Fi(int),SetFadeOut__Fi(int);
extern void exit(int) __attribute__((noreturn));
void Init__8CScene00RC13_SOpeningInfo(struct Scene*s,const void*info){tick=0;openingInfo=info;if(!SetupOpeningTexture__Fv())exit(0);if(!Open__Q22FU5CFilePCc(g_fileMain,"DATA\\SCENE.SDF"))exit(0);SelectUseData__FRC13_SOpeningInfo(info);if(!CreateLoadingRange__Fv())exit(0);sceneData=g_pArena;s->state=0;loadIndex=0;SetFadeIn__Fi(60);SetFadeOut__Fi(0);}
