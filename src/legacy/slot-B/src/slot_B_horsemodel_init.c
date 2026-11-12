typedef struct HorseFile {unsigned char unknown[16];} HorseFile;
typedef struct HorseModel {unsigned long long texture;void*data;unsigned int unknown_c;void*coords;unsigned char tail[12];} HorseModel;
typedef struct HorseMotion {unsigned int unknown;void*data;unsigned int tail[2];} HorseMotion;
extern HorseFile horse_tim[2],horse_model[2];
extern HorseModel gModelHorse[2];
extern HorseMotion gHorseMotion;
extern void free(void*);
extern void init_model_data(void*,void*);
extern unsigned long long init_model_texture(void*,int,int);
extern void init_motion_data(void*,int,int);
void InitHorseModel(void){{int i;HorseModel*model=gModelHorse;HorseFile*file=horse_model;for(i=1;i>=0;file++,i--,model++)init_model_data(model,file);}{int i,t;HorseModel *model=gModelHorse;HorseFile *file=horse_tim;for(i=0,t=251;i<2;i++,t+=5,file++,model++)model->texture=init_model_texture(file,i+27,t);}init_motion_data(&gHorseMotion,24,0);}
