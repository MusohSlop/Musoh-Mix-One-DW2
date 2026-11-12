typedef unsigned int u32;
struct CdFile {u32 sector,size;char name[16];unsigned char date[8];};
struct ReadMode {unsigned char retries,speed,pattern,pad;};
extern const unsigned char _ctype_[257];
extern char *strcpy(char *,const char *),*strcat(char *,const char *);
extern unsigned strlen(const char *);
extern int sceCdSearchFile(struct CdFile *,const char *),sceCdDiskReady(int);
extern int sceCdRead(u32,u32,void *,struct ReadMode *),sceCdSync(int),sceCdGetError(void);
static __inline__ void NormalizePath(char *path) {
 int index=strlen(path)-1;
 for(;index>0;--index){
  int ch=path[index];
  if(ch=='/')path[index]='\\';
  else {int upper=((_ctype_+1)[ch]&2)?ch-32:ch;path[index]=upper;}
 }
}
static __inline__ void FindFile(const char *name,struct CdFile *file){while(!sceCdSearchFile(file,name)){}}
static __inline__ void ReadSectors(u32 sector,u32 count,void *buffer,struct ReadMode *mode){
 mode->retries=10;mode->speed=1;mode->pattern=0;
 for(;;){if(sceCdDiskReady(1)!=2)continue;if(!sceCdRead(sector,count,buffer,mode))continue;sceCdSync(0);if(!sceCdGetError())break;}
}
extern void *pMemAlign(unsigned,unsigned);
void *cd_read(const char *name,u32 *size){
 char filename[96];struct CdFile file;char path[96];struct ReadMode mode;
 void *buffer;u32 aligned;
 path[0]='\\';strcpy(path+1,name);
 NormalizePath(path);
 strcpy(filename,path);strcat(filename,";1");
 FindFile(filename,&file);
 aligned=((file.size+2047)>>11)<<11;
 buffer=pMemAlign(64,aligned);
 if(buffer)ReadSectors(file.sector,aligned>>11,buffer,&mode);
 if(size)*size=file.size;
 return buffer;
}
