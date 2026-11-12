extern int check_wall_and_breakable(unsigned char*,unsigned char*,int,unsigned char,unsigned char);
int check_between_wall2(unsigned char*from,unsigned char*to,int mask,unsigned char flags,int extra){
 unsigned char here[2],next[2];int step[2],result=1;
 here[0]=from[0];here[1]=from[1];
 while(1){
  if(here[0]==to[0])step[0]=0;else if(here[0]<to[0])step[0]=1;else step[0]=-1;
  if(here[1]==to[1])step[1]=0;else if(here[1]<to[1])step[1]=1;else step[1]=-1;
  if(step[0]==0&&step[1]==0)break;
  next[0]=here[0]+step[0];next[1]=here[1]+step[1];
  if(check_wall_and_breakable(here,next,4,flags,flags)){
   if(step[0]&&step[1]){
    next[0]=here[0]+step[0];next[1]=here[1];
    if(check_wall_and_breakable(here,next,4,flags,flags)){
     next[0]=here[0];next[1]=here[1]+step[1];
     if(check_wall_and_breakable(here,next,4,flags,flags)){result=0;break;}
     else step[0]=0;
    }else step[1]=0;
   }else{result=0;break;}
  }
  here[0]+=step[0];here[1]+=step[1];
 }
 return result;
}
