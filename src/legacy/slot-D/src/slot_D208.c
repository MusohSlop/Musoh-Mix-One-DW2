extern unsigned char field_wall_data[33][33];
extern int fptosi(float),rand(void);
extern int check_wall_and_breakable(unsigned char*,unsigned char*,int,unsigned char,unsigned char);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): arg4 and arg5 are the index and history pointers (src/game_c/016_comalgo/get_target_unit.c) */
extern int search_target_point(float*,unsigned char*,void*,void*,void*,int);
int search_around_ud_target(float*position,void*target,unsigned char flags,void*arg4,void*arg5,int mask,int arg7){
#else
extern int search_target_point(float*,unsigned char*,void*,int,int,int);
int search_around_ud_target(float*position,void*target,unsigned char flags,int arg4,int arg5,int mask,int arg7){
#endif
 unsigned char here[2],point[2];
 int dirs[4][2]={{0,1},{1,0},{0,-1},{-1,0}};
 int found=0,i,index;
 here[0]=fptosi(position[0])/5000;
 here[1]=fptosi(position[2])/5000;
 index=rand()%4;
 for(i=0;i<4;i++,index++){
  index%=4;
  if(here[0]+dirs[index][0]<0)continue;
  if(here[1]+dirs[index][1]<0)continue;
  point[0]=here[0]+dirs[index][0];point[1]=here[1]+dirs[index][1];
  if(!(field_wall_data[point[0]*2+1][point[1]*2+1]&8))continue;
  if(!check_wall_and_breakable(here,point,mask,flags,flags)&&search_target_point(position,point,target,arg5,arg4,arg7)){
   found=1;break;
  }
 }
 return found;
}
