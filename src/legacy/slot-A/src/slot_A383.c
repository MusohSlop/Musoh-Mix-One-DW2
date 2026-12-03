typedef unsigned char u8;
extern int gDataSector[2];
extern void*pMemAlign(int,int);
extern int sceCdDiskReady(int),sceCdRead(int,int,void*,void*),sceCdSync(int),sceCdGetError(void);
extern void FlushCache(int);
static __inline__ void read_sectors(int sector,int count,void*buffer){u8 mode[4];mode[0]=10;mode[1]=1;mode[2]=0;while(sceCdDiskReady(1)!=2 || !sceCdRead(sector,count,buffer,mode) || (sceCdSync(0),sceCdGetError()!=0)){}}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* PC: no data cache to write back */
void sec_read_buf2(int sector,int count,void*buffer,int file){if(file<2&&gDataSector[file]){sector+=gDataSector[file];if(gDataSector[0])read_sectors(sector,count,buffer);}}
#else
void sec_read_buf2(int sector,int count,void*buffer,int file){if(file<2&&gDataSector[file]){sector+=gDataSector[file];if(gDataSector[0])read_sectors(sector,count,buffer);FlushCache(0);}}
#endif
