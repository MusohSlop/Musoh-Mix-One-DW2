typedef struct WallPoint {
 unsigned char x, z;
} WallPoint;

/* Differences and wall-grid coordinates use signed words. */
typedef int WallGridPoint[2];

static __inline__ void wall_step(WallGridPoint step, const WallPoint *from, const WallPoint *to)
{
 step[0] = to->x - from->x;
 step[1] = to->z - from->z;
}
extern unsigned char field_wall_data[33][33];
int check_wall_and_breakable(unsigned char *from_point, unsigned char *to_point,
                             int mask, unsigned char flags, unsigned char breakflags)
{
 const WallPoint *from = (const WallPoint *)from_point;
 const WallPoint *to = (const WallPoint *)to_point;
 WallGridPoint step, mid;
 int result = 0, cell;
 wall_step(step,from,to);
 if(to->x>=16||to->z>=16)goto blocked;
 cell=field_wall_data[to->x*2+1][to->z*2+1];
 if((cell&4)&&mask!=4)goto blocked;
 if((cell&flags)&&(cell&breakflags))goto blocked;
 if(step[0]==0&&step[1]==0)goto done;
 if(step[0]>0)step[0]=1;else if(step[0]<0)step[0]=-1;else step[0]=0;
 if(step[1]>0)step[1]=1;else if(step[1]<0)step[1]=-1;else step[1]=0;
 mid[0]=step[0]+from->x*2+1;mid[1]=step[1]+from->z*2+1;
 {int bits=flags|(flags<<2);unsigned char edge=field_wall_data[mid[0]][mid[1]];
  if(!(edge&bits))goto done;
  if((field_wall_data[from->x*2+1][from->z*2+1]&8)&&!(edge&(breakflags|(breakflags<<2))))goto done;
  if(step[0]==0||step[1]==0)goto blocked;
  if(!(field_wall_data[from->x*2+1][mid[1]]&bits)&&!(field_wall_data[mid[0]][(from->z+step[1])*2+1]&bits))goto done;
  if((field_wall_data[mid[0]][from->z*2+1]&bits)||(field_wall_data[(from->x+step[0])*2+1][mid[1]]&bits))goto blocked;
 }
 goto done;
blocked:result=1;
done:return result;
}
