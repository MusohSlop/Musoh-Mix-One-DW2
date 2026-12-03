struct File202{int sector,size,pad[2];};
struct Stage202{struct File202 files[5];};
struct Main202{unsigned char pad[0x3e91],stage,pad2[6];int mode;};
struct Cell202{unsigned char pad[7],status,tail[8];};
struct Search202{int flag;unsigned char point[2],pad[2];int tail[2];};
struct Algo202{unsigned char pad[8];int searchCount;unsigned char tail[68];};
extern struct Main202 maindata;
extern struct Stage202 algo_file_sec[8];
extern struct Cell202 map_info[256];
extern struct Search202 search_map_data[];
extern struct Algo202 algo_buff;
extern unsigned char field_wall_data[33][33],block_data[80][80];
extern void*sec_read(int,int);
extern void free(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memcpy(void*,const void*,__SIZE_TYPE__);
#else
extern void*memcpy(void*,const void*,unsigned);
#endif
extern void calc_block_cnt(void);
void init_map_info(void){
 unsigned i,j,k;void*p;
 for(i=0;i<16;i++)for(j=0;j<16;j++)map_info[i*16+j].status=3;
 p=sec_read(algo_file_sec[maindata.stage].files[1].sector,algo_file_sec[maindata.stage].files[1].size);
 memcpy(field_wall_data,p,1089);free(p);
 k=2;
 for(j=0;j<33;j++)for(i=0;i<33;i++){
  if(i%2==1&&j%2==1&&(field_wall_data[i][j]&128)){
   search_map_data[k].point[0]=i/2;search_map_data[k].point[1]=j/2;k++;
  }
 }
 algo_buff.searchCount=k-2;
 if(maindata.mode==1){
  for(j=0;j<33;j++)for(i=0;i<33;i++){
   if(i%2==1&&j%2==1){
    if(field_wall_data[i][j]&4){if(field_wall_data[i][j]&0x30)field_wall_data[i][j]^=0x30;}
    else field_wall_data[i][j]^=0x30;
   }else if(field_wall_data[i][j]&12)field_wall_data[i][j]^=16;
  }
 }
 p=sec_read(algo_file_sec[maindata.stage].files[0].sector,algo_file_sec[maindata.stage].files[0].size);
 memcpy(block_data,p,6400);free(p);
 calc_block_cnt();
}
