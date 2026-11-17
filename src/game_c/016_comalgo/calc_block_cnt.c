typedef unsigned char u8;
struct MapCell {
 u8 departures[2], arrivals[2];
 u8 capacity[3], status;
 signed char groups[2];
 u8 units[2];
 unsigned mask;
};
extern struct MapCell map_info[16 * 16];
extern u8 block_data[80][80],field_wall_data[33][33];
static __inline__ void Available(u8 *block,int special,int flags[2],int *count0,int *count1){
 flags[0]=0;flags[1]=0;
 if(special){
  unsigned value=*block;
  if(!(value&1)||!(value&2)||!(value&128)){
   ++*count0;++*count1;flags[0]=1;flags[1]=1;
  }
 }else{
  if(!(*block&129)){flags[0]=1;++*count0;}
  if(!(*block&130)){flags[1]=1;++*count1;}
 }
}
void calc_block_cnt(void){
 int row,column;
 for(row=0;row<16;++row){
  for(column=0;column<16;++column){
   int count0=0,count1=0,any=0,innerRow;
   int special=field_wall_data[row*2+1][column*2+1]&8;
   for(innerRow=0;innerRow<5;++innerRow){
    u8 *block=&block_data[row*5+innerRow][column] + column*4;int remaining;
    for(remaining=4;remaining>=0;--remaining,++block){
     int flags[2];
     Available(block,special,flags,&count0,&count1);
     if(flags[0]||flags[1])++any;
    }
   }
   map_info[row * 16 + column].capacity[2]=any;
   map_info[row * 16 + column].capacity[0]=count0;
   map_info[row * 16 + column].capacity[1]=count1;
  }
 }
}
