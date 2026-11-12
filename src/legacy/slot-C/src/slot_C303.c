struct Door75 {unsigned char side,unknown,x,y,unknown4,event;};
struct DoorSet75 {unsigned char prefix[2],count,header[25];struct Door75 door[1];};
extern struct {unsigned char prefix[16],opened[44];struct DoorSet75 *doors;unsigned char tail[16];} algo_buff;
extern struct {unsigned char prefix[0x3e91],scenario,gap[6];int side;} maindata;
extern unsigned char field_wall_data[1089];
extern void SetMobjEventFlag(unsigned char);
void scenario_open_door_init(void) {
 int i;
 for(i=0;i<algo_buff.doors->count;i++) {
  if(maindata.side==algo_buff.doors->door[i].side) {
   unsigned char *wall=&field_wall_data[algo_buff.doors->door[i].y+algo_buff.doors->door[i].x*33];
   unsigned char flags=*wall;
   if(flags&12) {
    algo_buff.opened[i]=1;
    *wall=flags&3;
    SetMobjEventFlag(algo_buff.doors->door[i].event+246);
    if(maindata.scenario==2)field_wall_data[359]&=3;
   }
  }
 }
}
