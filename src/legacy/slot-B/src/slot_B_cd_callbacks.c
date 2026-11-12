extern void sceGsSyncV(int),DisableIntc(int),RemoveIntcHandler(int,int);
extern int giIntcHandlerID;
void stop_main_callback(void){sceGsSyncV(0);sceGsSyncV(0);DisableIntc(2);RemoveIntcHandler(2,giIntcHandlerID);}
extern int sceCdSeek(unsigned int),sceCdSearchFile(void *,char *);
void SeekToSector(unsigned int sector){while(!sceCdSeek(sector)) {}}
void SearchCdFile(void *info,char *name){while(!sceCdSearchFile(info,name)) {}}
