struct Cell135{unsigned char pad[8],count[2],amount[2],tail[4];};
extern struct Cell135 map_info[256];
static __inline__ unsigned char AddAmount(unsigned char value,signed char amount){return amount+value;}
void change_map_info_group(unsigned char*from,unsigned char*to,int group,signed char amount){
 map_info[from[0]*16+from[1]].count[group]--;
 map_info[from[0]*16+from[1]].amount[group]-=amount;
 map_info[to[0]*16+to[1]].count[group]++;
 map_info[to[0]*16+to[1]].amount[group]=AddAmount(map_info[to[0]*16+to[1]].amount[group],amount);
}
