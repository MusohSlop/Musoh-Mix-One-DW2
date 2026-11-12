typedef unsigned char u8;
extern int gDataSector[2];
extern void*pMemAlign(int,int);
extern int sceCdDiskReady(int),sceCdRead(int,int,void*,void*),sceCdSync(int),sceCdGetError(void);
extern void FlushCache(int);
static __inline__ void read_sectors(int sector,int count,void*buffer){u8 mode[4];mode[0]=10;mode[1]=1;mode[2]=0;while(sceCdDiskReady(1)!=2 || !sceCdRead(sector,count,buffer,mode) || (sceCdSync(0),sceCdGetError()!=0)){}}
void*sec_read2(int sector,int count,int file){void*result=0;if(file<2&&gDataSector[file]){void*buffer;sector+=gDataSector[file];buffer=pMemAlign(64,count<<11);if(buffer)read_sectors(sector,count,buffer);result=buffer;}return result;}
