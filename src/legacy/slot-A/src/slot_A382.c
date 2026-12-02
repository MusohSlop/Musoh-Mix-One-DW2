struct ReadMode {unsigned char retries,speed,pattern,pad;};
extern int gDataSector[2];
extern void*pMemAlign(int,unsigned int);
extern int sceCdDiskReady(int),sceCdRead(unsigned int,unsigned int,void*,struct ReadMode*),sceCdSync(int),sceCdGetError(void);
extern void FlushCache(int);
static __inline__ void ReadData(int sector,int count,void*buffer){struct ReadMode mode;mode.retries=10;mode.speed=1;mode.pattern=0;while(sceCdDiskReady(1)!=2 || !sceCdRead(sector,count,buffer,&mode) || (sceCdSync(0),sceCdGetError()!=0)){}}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* PC: no data cache to write back */
void sec_read_buf(int sector,int count,void*buffer){if(gDataSector[0]){sector+=gDataSector[0];ReadData(sector,count,buffer);}}
#else
void sec_read_buf(int sector,int count,void*buffer){if(gDataSector[0]){sector+=gDataSector[0];ReadData(sector,count,buffer);FlushCache(0);}}
#endif
