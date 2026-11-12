extern unsigned char field_wall_data[33][33];
extern int check_wall(unsigned char*,unsigned char*,unsigned char);
int check_between_wall(unsigned char*from,unsigned char*to,unsigned char mask){
 unsigned char here[2],target[2],next[2];int step[2],result=0,passes,pass;
 if(((field_wall_data[to[0]*2+1][to[1]*2+1]&mask)&&!(field_wall_data[to[0]*2+1][to[1]*2+1]&8)) || ((field_wall_data[from[0]*2+1][from[1]*2+1]&mask)&&!(field_wall_data[from[0]*2+1][from[1]*2+1]&8))){passes=0;result=255;}
 else if(from[0]==to[0]&&from[1]==to[1]){passes=0;result=0;}
 else {passes=1;if(from[0]!=to[0]&&from[1]!=to[1])passes=2;}
 for(pass=0;pass<passes;pass++){
  if(pass==0){result=0;here[0]=from[0];here[1]=from[1];target[0]=to[0];target[1]=to[1];}
  else {if(result==255)break;result=0;here[0]=to[0];here[1]=to[1];target[0]=from[0];target[1]=from[1];}
  while(1){
   if(here[0]==target[0])step[0]=0;else if(here[0]<target[0])step[0]=1;else step[0]=-1;
   if(here[1]==target[1])step[1]=0;else if(here[1]<target[1])step[1]=1;else step[1]=-1;
   if(step[0]==0&&step[1]==0)break;
   next[0]=here[0]+step[0];next[1]=here[1]+step[1];
   if(check_wall(here,next,mask)){
    if(step[0]&&step[1]){
     next[0]=here[0]+step[0];next[1]=here[1];
     if(check_wall(here,next,mask)){
      next[0]=here[0];next[1]=here[1]+step[1];
      if(check_wall(here,next,mask)){result=255;break;}else step[0]=0;
     }else step[1]=0;
    }else{result=255;break;}
   }
   if(step[0]&&step[1])result++;
   result++;
   here[0]+=step[0];here[1]+=step[1];
  }
 }
 return result;
}
