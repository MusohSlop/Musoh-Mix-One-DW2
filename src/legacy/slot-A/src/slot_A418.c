typedef unsigned long long U64;
typedef struct SectorFile{int sector,count;unsigned reserved[2];}SectorFile;
typedef struct ModelData{U64 header;unsigned char*buffer;unsigned flags;void*parts;unsigned char*extra;unsigned reserved[2];}ModelData;
extern int gStageModelTable[8][23],gModelTable[40];extern ModelData gModelData[39];extern SectorFile model_file_sec[39],face_mot_sec[39];
extern int SetSectorReadList(int,int,void*);
void read_stage_model(int first,int stage){int i,*t;ModelData*model;t=gModelTable;*t=first;t++;for(i=0;i<23;i++,t++){if((*t=gStageModelTable[stage][i])==-1)break;}model=gModelData;t=gModelTable;i=0;while(*t!=-1){{int id=*t;int mc=model_file_sec[id].count,fc=face_mot_sec[id].count;SetSectorReadList(model_file_sec[id].sector,mc+fc,&model->buffer);model->extra=model->buffer+model_file_sec[id].count*2048;}i++;t++;model++;}for(;i<39;i++,model++){model->header=0;model->buffer=0;model->flags=0;model->parts=0;model->extra=0;}}
