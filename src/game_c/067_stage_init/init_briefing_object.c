#include "region.h"
/* France and Germany: the disc data after the European files starts 0xf2c / 0xe44 sectors later. */
#if DW2_REGION == DW2_REGION_FR
#define FRDE_SEC(n) ((n) + 0xf2c)
#elif DW2_REGION == DW2_REGION_DE
#define FRDE_SEC(n) ((n) + 0xe44)
#else
#define FRDE_SEC(n) (n)
#endif
typedef unsigned long long u64;
typedef struct {unsigned header,type,qwords;char pad[36];u64 texture;} Command;
typedef struct {unsigned qwords;char pad[28];int count;char pad2[12];} Primitive;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {unsigned data;unsigned flags;} ObjectEntry;   /* PC (64-bit): data keeps its offset from the group (include/020_stage.h) */
#else
typedef struct {Primitive *data;unsigned flags;} ObjectEntry;
#endif
typedef struct {int count;ObjectEntry entries[1];} ObjectGroup;
typedef struct {int count;unsigned groups[1];} ObjectFile;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (native plan Step 9, 64-bit): the sizes these have in the briefing's object file; ObjectEntry.data is a file
   offset (made a pointer in place on the PS2; kept as the offset on the PC), so it stays 4 bytes */
typedef char dw2_size_Command[sizeof(Command) == 56 ? 1 : -1];
typedef char dw2_size_Primitive[sizeof(Primitive) == 48 ? 1 : -1];
typedef char dw2_size_ObjectEntry[sizeof(ObjectEntry) == 8 ? 1 : -1];
typedef char dw2_size_ObjectGroup[sizeof(ObjectGroup) == 12 ? 1 : -1];
typedef char dw2_size_ObjectFile[sizeof(ObjectFile) == 8 ? 1 : -1];
#endif
extern u64 Stg_tex0_buff[90];
extern ObjectFile *Briefing_objp;
extern void *sec_read(int,int);
static inline void patch_primitives(Primitive *primitive,int count,u64 *textures) {
 int i,j;
 u64 *table=textures?textures:Stg_tex0_buff;
 for(i=0;i<count;i++) {
  unsigned length=primitive->qwords;
  int n=primitive->count;
  Command *command=(Command*)(primitive+1);
  for(j=0;j<n;j++) {
   unsigned size=command->qwords;
   if(command->type==1)command->texture=table[(unsigned)command->texture];
   command=(Command*)((char*)command+(size<<4));
  }
  primitive=(Primitive*)((char*)primitive+(length<<4)+16);
 }
}
static inline void relocate_group(ObjectGroup *group,u64 *textures) {
 int i,n=group->count;
 ObjectEntry *entry=group->entries;
 for(i=0;i<n;i++,entry++) {
  unsigned flags=entry->flags;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(!(flags&0x30000000) && (flags&255))patch_primitives((Primitive*)((char*)group+(int)entry->data),flags&255,textures);
#else
  entry->data=(Primitive*)((unsigned)entry->data+(unsigned)group);
  if(!(flags&0x30000000) && (flags&255))patch_primitives(entry->data,flags&255,textures);
#endif
 }
}
static inline void relocate_file(ObjectFile *file,u64 *textures) {
 int i,n=file->count;
 unsigned *entry=file->groups;
 for(i=0;i<n;i++,entry++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  relocate_group((ObjectGroup*)((char*)file+(int)*entry),textures);   /* PC (64-bit): the file keeps each group's offset */
#else
  *entry+=(unsigned)file;
  relocate_group((ObjectGroup*)*entry,textures);
#endif
 }
}
void init_briefing_object(void) {
#if DW2_REGION >= DW2_REGION_EU
 Briefing_objp=sec_read(FRDE_SEC(0xde3d),5);
#elif DW2_REGION >= DW2_REGION_US
 Briefing_objp=sec_read(58836,5);
#else
 Briefing_objp=sec_read(59076,5);
#endif
 relocate_file(Briefing_objp,Stg_tex0_buff);
}
