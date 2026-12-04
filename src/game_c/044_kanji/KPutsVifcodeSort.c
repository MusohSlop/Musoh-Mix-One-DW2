#include "044_kanji.h"
extern unsigned int tmpno[256];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memcpy(void *,const void *,__SIZE_TYPE__);
#else
extern void *memcpy(void *,const void *,unsigned int);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *,int,__SIZE_TYPE__);
#else
extern void *memset(void *,int,unsigned int);
#endif
void KPutsVifcodeSort(void)
{
#if DW2_REGION >= DW2_REGION_US
    unsigned int i,j,count;
    kc.sp_enabled=0;
    for(i=0,count=0;i<KC_ENTRIES;i++) {
#else
    unsigned int i,j,count=0;
    kc.sp_enabled=0;
    for(i=0;i<KC_ENTRIES;i++) {
#endif
        if(kc.entry[i].active) tmpno[count++]=i;
    }
    if(count) {
        for(i=0;i<count-1;i++) {
            unsigned int start=kc.entry[tmpno[i]].start;
            for(j=i+1;j<count;j++) {
                unsigned int other=tmpno[j];
                unsigned int next=kc.entry[other].start;
                if(next<start) {
                    unsigned int temp=tmpno[i];
                    start=next;
                    tmpno[i]=other;
                    tmpno[j]=temp;
                }
            }
        }
        for(i=0;i<count;i++) {
            unsigned int id=tmpno[i],first=kc.entry[id].start,last=kc.entry[id].end;
            int size=last-first+1;
            if(first!=(unsigned int)kc.sp_enabled) {
                memcpy(&kc.sprite[kc.sp_enabled],&kc.sprite[first],size*sizeof(kc.sprite[0]));
                memcpy(kc.sp_anim[kc.sp_enabled],kc.sp_anim[first],size*sizeof(kc.sp_anim[0]));
                kc.entry[id].start=kc.sp_enabled;
                kc.sp_enabled+=size;
                kc.entry[id].end=kc.sp_enabled-1;
                if(first<(unsigned int)kc.sp_enabled) first=kc.sp_enabled;
                size=last-first+1;
                memset(&kc.sprite[first],0,size*sizeof(kc.sprite[0]));
                memset(kc.sp_anim[first],0,size*sizeof(kc.sp_anim[0]));
            } else {
                kc.entry[id].start=first;
                kc.sp_enabled+=size;
                kc.entry[id].end=kc.sp_enabled-1;
            }
        }
    }
}
