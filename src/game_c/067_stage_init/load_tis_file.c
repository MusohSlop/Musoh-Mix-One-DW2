#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define STAGE_TIM2_ID 568 /* EU texture id base */
#else
#define STAGE_TIM2_ID 680
#endif
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef struct {u32 unused,offset;u16 index,color,type,pad;} TextureEntry;
typedef struct {int count;TextureEntry entries[1];} TextureFile;
extern u64 load_tim2_to_adr(void *,u64,int);
extern u64 get_next_tbuff_adr(u64);
extern u64 load_tim_clut_to_adr(void *,u64,u64 *);
extern u64 load_tim_to_adr(void *,u64,int,int);
extern u64 (*gulTexData)[4];
u64 load_tis_file(TextureFile *file,u64 *table,int color_limit,int texture_index,int color_base) {
    u64 next=gulTexData[texture_index][0];
    TextureEntry *entry=file->entries;
    int i,serial=0,count=file->count;
    for(i=0;i<count;++i,++entry) {
        void *image=(char *)file+entry->offset;
        u64 tex;
        if(entry->type==6) {
            tex=load_tim2_to_adr(image,next,STAGE_TIM2_ID+serial++);
            next=get_next_tbuff_adr(tex);
            table[entry->index]=tex;
        } else {
            if(entry->color>=color_limit)tex=load_tim_clut_to_adr(image,next,&next);
            else {tex=load_tim_to_adr(image,next,color_base+entry->color,0);next=get_next_tbuff_adr(tex);}
            if(entry->type!=5)table[entry->index]=tex;
        }
    }
    return next;
}
