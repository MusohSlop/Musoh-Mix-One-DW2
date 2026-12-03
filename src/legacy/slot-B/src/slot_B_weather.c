typedef struct StageFile {int sector,size;int pad[2];} StageFile;
extern StageFile weatherFile[8];
extern unsigned char weather[256];
extern void*sec_read(int,int);
extern void free(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memcpy(void*,const void*,__SIZE_TYPE__);
#else
extern void*memcpy(void*,const void*,unsigned int);
#endif
void OpenWeatherFile(int stage){void*data=sec_read(weatherFile[stage].sector,weatherFile[stage].size);memcpy(weather,data,256);free(data);}
