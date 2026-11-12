struct Search238{int flag;unsigned char point[2],pad[2];int tail[2];};
struct Algo238{unsigned char pad[8];int count;unsigned char tail[68];};
extern struct Search238 search_map_data[];
extern struct Algo238 algo_buff;
extern unsigned char mutual_dist_low[54][54],mutual_dist_high[54][54];
extern int check_between_wall(unsigned char*,unsigned char*,int);
void calc_mutual_dist(int high){
 int i,j;
 for(i=2;i<algo_buff.count+2;i++)for(j=2;j<algo_buff.count+2;j++){
  if(j<i)continue;
  mutual_dist_low[i][j]=mutual_dist_low[j][i]=check_between_wall(search_map_data[i].point,search_map_data[j].point,1);
 }
 if(high){
  for(i=2;i<algo_buff.count+2;i++)for(j=2;j<algo_buff.count+2;j++){
   if(j<i)continue;
   mutual_dist_high[i][j]=mutual_dist_high[j][i]=check_between_wall(search_map_data[i].point,search_map_data[j].point,2);
  }
 }
}
