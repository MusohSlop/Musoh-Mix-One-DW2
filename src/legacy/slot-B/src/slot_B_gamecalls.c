extern float gZeroVector[4],Ambient[4];
extern void set_light_vector(int,float *),set_light_color(int,float *),InitLocalLight(void),SetLight(void);
void InitLight(void){set_light_vector(1,gZeroVector);set_light_color(1,gZeroVector);set_light_vector(2,gZeroVector);set_light_color(2,gZeroVector);InitLocalLight();SetLight();}
void SetAmbient(float *color){Ambient[0]=color[0];Ambient[1]=color[1];Ambient[2]=color[2];Ambient[3]=1;}
extern void clearList(void),setup_loat_tex(void);
void setup_sheet(void){clearList();setup_loat_tex();}
extern void *sceDmaGetChan(int);
extern void sceDmaSend(void *,void *);
extern unsigned char ParticleMpgStart[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* where the particle program is, for it to run without the vector unit (port/src/native_stage.c) */
extern void dw2_native_particle_code(const void*);
void particle_mpg_send(void){void *chan=sceDmaGetChan(1);sceDmaSend(chan,ParticleMpgStart);dw2_native_particle_code(ParticleMpgStart);}
#else
void particle_mpg_send(void){void *chan=sceDmaGetChan(1);sceDmaSend(chan,ParticleMpgStart);}
#endif
typedef unsigned long long u64;
extern u64 SHEET_TAG[2];
void getSheetGiftag(u64 *out){out[0]=SHEET_TAG[0]+1;out[1]=SHEET_TAG[1];}
