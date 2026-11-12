extern unsigned char field_wall_data[33][33];
extern int abs(int),check_between_wall2(unsigned char*,unsigned char*,int,unsigned char,int);
void get_nearest_ud_point(unsigned char*from,unsigned char*to,int mask,unsigned char flags){
 int best=abs(to[0]-from[0])+abs(to[1]-from[1]),distance;
 unsigned char point[2];
 for(point[0]=0;point[0]<16;point[0]++)for(point[1]=0;point[1]<16;point[1]++){
  if(field_wall_data[point[0]*2+1][point[1]*2+1]&8){
   distance=abs(point[0]-from[0])+abs(point[1]-from[1]);
   if(distance<best&&(check_between_wall2(from,point,mask,flags,0)||check_between_wall2(point,from,mask,flags,0))){
    best=distance;to[0]=point[0];to[1]=point[1];
   }
  }
 }
 if(to[0]==0&&to[1]==0){
  int i,j;best=32;
  for(i=0;i<16;i++)for(j=0;j<16;j++){
   if(field_wall_data[i*2+1][j*2+1]&8){
    distance=abs(i-from[0])+abs(j-from[1]);
    if(distance<best){to[0]=i;to[1]=j;}
   }
  }
 }
}
