extern int gDataSector[2];extern char*gDataFileName[2];
extern int sceCdSearchFile(void*,char*);
void InitFilePosInfo(void){int data[8];void*pos=data;int i;for(i=0;i<2;i++){char*name=gDataFileName[i];while(!sceCdSearchFile(pos,name));gDataSector[i]=data[0];}}
