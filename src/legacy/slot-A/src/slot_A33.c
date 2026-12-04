typedef unsigned char u8;
typedef unsigned int u128 __attribute__((mode(TI)));
extern int mm_data[];
extern u8 gPlayerData[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_motion(float,int,void *);   /* as defined */
#define set_motion(m,w,f) (set_motion)(f,m,w)
#else
extern void set_motion(int,void *,float);
#endif
extern u128 Ambient;
typedef struct {u128 vector,color;} Light;
extern Light gLightInfo[];
void minimap_disp(int mode){mm_data[1]=mode;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void SetPlayerMotion(int motion){set_motion(motion,*(void**)(gPlayerData+(__SIZEOF_POINTER__ == 8 ? 40 : 36)),0);}
#else
void SetPlayerMotion(int motion){set_motion(motion,*(void**)(gPlayerData+36),0);}
#endif
