struct ReadMode {unsigned char retries,speed,pattern,pad;};
extern int gDataSector[2];
extern void*pMemAlign(int,unsigned int);
extern int sceCdDiskReady(int),sceCdRead(unsigned int,unsigned int,void*,struct ReadMode*),sceCdSync(int),sceCdGetError(void);
extern void FlushCache(int);
static __inline__ void ReadData(int sector,int count,void*buffer){struct ReadMode mode;mode.retries=10;mode.speed=1;mode.pattern=0;while(sceCdDiskReady(1)!=2 || !sceCdRead(sector,count,buffer,&mode) || (sceCdSync(0),sceCdGetError()!=0)){}}
void*sec_read(int sector,int count){void*result=0;if(gDataSector[0]){void*buffer;sector+=gDataSector[0];buffer=pMemAlign(64,count*2048);if(buffer)ReadData(sector,count,buffer);result=buffer;}return result;}
