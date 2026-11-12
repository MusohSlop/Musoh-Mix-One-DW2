typedef struct StageFile {int sector,size;int pad[2];} StageFile;
extern StageFile sebFile[8];
extern void*pAreaSeHead;
extern void*sec_read(int,int);
extern void*malloc(unsigned int);
extern void free(void*);
extern void*memcpy(void*,const void*,unsigned int);
void OpenAreaSeFile(int stage){void*data=sec_read(sebFile[stage].sector,sebFile[stage].size);void*area=malloc(0x1900);if(area){pAreaSeHead=area;memcpy(area,data,0x1900);}free(data);}
