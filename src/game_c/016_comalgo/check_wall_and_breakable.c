static __inline__ void diff226(int*d,unsigned char*from,unsigned char*to){d[0]=to[0]-from[0];d[1]=to[1]-from[1];}
extern unsigned char field_wall_data[33][33];
int check_wall_and_breakable(unsigned char*from,unsigned char*to,int mask,unsigned char flags,unsigned char breakflags){
 int step[2],mid[2],result=0;int cell;
 diff226(step,from,to);
 if(to[0]>=16||to[1]>=16)goto blocked;
 cell=field_wall_data[to[0]*2+1][to[1]*2+1];
 if((cell&4)&&mask!=4)goto blocked;
 if((cell&flags)&&(cell&breakflags))goto blocked;
 if(step[0]==0&&step[1]==0)goto done;
 if(step[0]>0)step[0]=1;else if(step[0]<0)step[0]=-1;else step[0]=0;
 if(step[1]>0)step[1]=1;else if(step[1]<0)step[1]=-1;else step[1]=0;
 mid[0]=step[0]+from[0]*2+1;mid[1]=step[1]+from[1]*2+1;
 {int bits=flags|(flags<<2);unsigned char edge=field_wall_data[mid[0]][mid[1]];
  if(!(edge&bits))goto done;
  if((field_wall_data[from[0]*2+1][from[1]*2+1]&8)&&!(edge&(breakflags|(breakflags<<2))))goto done;
  if(step[0]==0||step[1]==0)goto blocked;
  if(!(field_wall_data[from[0]*2+1][mid[1]]&bits)&&!(field_wall_data[mid[0]][(from[1]+step[1])*2+1]&bits))goto done;
  if((field_wall_data[mid[0]][from[1]*2+1]&bits)||(field_wall_data[(from[0]+step[0])*2+1][mid[1]]&bits))goto blocked;
 }
 goto done;
blocked:result=1;
done:return result;
}
