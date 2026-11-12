extern unsigned char block_data[80][80];
void can_put_base_block(signed char *point,unsigned char mask){
 signed char origin[2],next[2];int i;
 origin[0]=point[0]/5*5;origin[1]=point[1]/5*5;
 for(i=0;i<25;i++){
  int x=i/5,y=i%5;
  next[0]=origin[0]+(point[0]+x)%5;
  next[1]=origin[1]+(point[1]+y)%5;
  if(!(block_data[next[0]][next[1]]&mask)){
   point[0]=next[0];point[1]=next[1];break;
  }
 }
}
