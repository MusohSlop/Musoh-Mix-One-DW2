#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
extern void sceGsSyncV(int),DisableIntc(int),RemoveIntcHandler(int,int);
extern int giIntcHandlerID;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void stop_main_callback(void){r_vsync();r_vsync();DisableIntc(2);RemoveIntcHandler(2,giIntcHandlerID);}
#else
void stop_main_callback(void){sceGsSyncV(0);sceGsSyncV(0);DisableIntc(2);RemoveIntcHandler(2,giIntcHandlerID);}
#endif
extern int sceCdSeek(unsigned int),sceCdSearchFile(void *,char *);
void SeekToSector(unsigned int sector){while(!sceCdSeek(sector)) {}}
void SearchCdFile(void *info,char *name){while(!sceCdSearchFile(info,name)) {}}
