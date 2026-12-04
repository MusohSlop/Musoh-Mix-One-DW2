#include "region.h"
struct File196{int sector,size,pad[2];};
struct Stage196{struct File196 files[5];};
struct Main196{unsigned char pad[0x3e91],stage;};
extern struct Main196 maindata;
extern struct Stage196 algo_file_sec[8];
extern unsigned char group_def_data[2][8160];
extern unsigned short map_target_index[512];
extern unsigned char map_target_data[2560];
extern void*sec_read(int,int);
extern void free(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memcpy(void*,const void*,__SIZE_TYPE__);
#else
extern void*memcpy(void*,const void*,unsigned);
#endif
#if DW2_REGION >= DW2_REGION_US
void read_data(int groups){
 unsigned i;unsigned char*p;
 if(groups)
 for(i=0;i<2;i++){
  p=sec_read(algo_file_sec[maindata.stage].files[i+2].sector,algo_file_sec[maindata.stage].files[i+2].size);
  memcpy(group_def_data[i],p,8160);
  free(p);
 }
#else
void read_data(void){
 unsigned i;unsigned char*p;
 for(i=0;i<2;i++){
  p=sec_read(algo_file_sec[maindata.stage].files[i+2].sector,algo_file_sec[maindata.stage].files[i+2].size);
  memcpy(group_def_data[i],p,8160);
  free(p);
 }
#endif
 p=sec_read(algo_file_sec[maindata.stage].files[4].sector,algo_file_sec[maindata.stage].files[4].size);
 memcpy(map_target_index,p,1024);
 memcpy(map_target_data,p+1024,(map_target_index[510]+map_target_index[511])*4);
 free(p);
}
