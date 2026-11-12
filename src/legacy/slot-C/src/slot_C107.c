typedef unsigned long long u64;
typedef struct Records107 {int entry[330][4];} Records107;
typedef struct Block107 {int values[28];} Block107;
typedef struct Values107 {int values[3];} Values107;
typedef struct Save107 {char header[0x140];Records107 records;char screen[16];u64 group_a[56],group_b[168];Block107 group_c;char gap[0xb0];Values107 values;char tail[0x184];} Save107;
extern Save107 gstatus,*musou_loadp;
extern void OptionDataPreparation(void);
void MusouLoadPLoad(unsigned int mode)
{
 Save107 *save=musou_loadp;
 switch(mode){
 case 0:gstatus=*save;OptionDataPreparation();break;
 case 1:
  __builtin_memcpy(&gstatus.records,&save->records,sizeof(gstatus.records));
  __builtin_memcpy(gstatus.group_a,save->group_a,sizeof(gstatus.group_a));
  __builtin_memcpy(gstatus.group_b,save->group_b,sizeof(gstatus.group_b));
  __builtin_memcpy(&gstatus.group_c,&save->group_c,sizeof(gstatus.group_c));
  __builtin_memcpy(&gstatus.values,&save->values,sizeof(gstatus.values));break;
 case 2:__builtin_memcpy(gstatus.group_a,save->group_a,sizeof(gstatus.group_a));break;
 }
}
