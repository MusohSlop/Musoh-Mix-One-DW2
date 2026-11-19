typedef struct WallPoint {
 unsigned char x, z;
} WallPoint;

extern unsigned char field_wall_data[33][33];
int check_wall_and_breakable(unsigned char *from_point, unsigned char *to_point,
                             int mask, unsigned char flags, unsigned char breakflags)
{
 const WallPoint *from = (const WallPoint *)from_point;
 const WallPoint *to = (const WallPoint *)to_point;
 int step[2], mid[2];
 int result = 0, cell;
 step[0]=to->x-from->x;step[1]=to->z-from->z;
 if(to->x>=16||to->z>=16)result=1;
 else{
  cell=field_wall_data[to->x*2+1][to->z*2+1];
  if((cell&4)&&mask!=4)result=1;
  else if((cell&flags)&&(cell&breakflags))result=1;
  else if(step[0]!=0||step[1]!=0){
   int bits;unsigned char edge;
   if(step[0]>0)step[0]=1;else if(step[0]<0)step[0]=-1;else step[0]=0;
   if(step[1]>0)step[1]=1;else if(step[1]<0)step[1]=-1;else step[1]=0;
   mid[0]=step[0]+from->x*2+1;mid[1]=step[1]+from->z*2+1;
   bits=flags|(flags<<2);edge=field_wall_data[mid[0]][mid[1]];
   if(!(edge&bits))goto done;
   if(((cell=field_wall_data[from->x*2+1][from->z*2+1])&8)&&!(edge&(breakflags|(breakflags<<2))))goto done;
   if(step[0]==0||step[1]==0)goto blocked;
   if(!(field_wall_data[from->x*2+1][mid[1]]&bits)&&!(field_wall_data[mid[0]][(step[1]+from->z)*2+1]&bits))goto done;
   if((field_wall_data[mid[0]][from->z*2+1]&bits)||(field_wall_data[(step[0]+from->x)*2+1][mid[1]]&bits))goto blocked;
   goto done;
  blocked:result=1;
  }
 }
done:return result;
}
