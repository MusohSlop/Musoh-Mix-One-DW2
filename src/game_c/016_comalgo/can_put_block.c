struct Player354{char pad[416];float x,y,z;};struct Main354{char pad[0x3e30];struct Player354*player;};
extern struct Main354 maindata;extern unsigned char block_data[80][80];extern int fptosi(float);
static __inline__ float distance357(struct Player354*p,float*point){float dx=p->x-point[0],dz=p->z-point[1];return dx*dx+dz*dz;}
int can_put_block(float*position,int mode){
 signed char point[2],base[2],current[2];float target[2];int found=0,index,i;struct Player354*player;
 if(!mode){
 current[0]=fptosi(position[0])/1000;current[1]=fptosi(position[1])/1000;
 if(block_data[current[0]][current[1]]&8){
  base[0]=current[0]/5*5;base[1]=current[1]/5*5;index=current[0]%5*5+current[1]%5;player=maindata.player;
  for(i=0;i<25;i++){
   float dx,dz;index=(index+1)%25;point[0]=base[0]+index/5;point[1]=base[1]+index%5;
   if(block_data[point[0]][point[1]]&8)continue;
   target[0]=point[0]*1000.0f+500.0f;target[1]=point[1]*1000.0f+500.0f;
   if(distance357(player,target)>25000000.0f){position[0]=target[0];position[1]=target[1];found=1;break;}
  }
 }else{position[0]=current[0]*1000.0f+500.0f;position[1]=current[1]*1000.0f+500.0f;found=1;}
 if(!found){
  base[0]=current[0]/5*5;base[1]=current[1]/5*5;index=current[0]%5*5+current[1]%5;player=maindata.player;
  for(i=0;i<25;i++){
   float dx,dz;index=(index+1)%25;point[0]=base[0]+index/5;point[1]=base[1]+index%5;
   if(block_data[point[0]][point[1]]&8)continue;
   target[0]=point[0]*1000.0f+500.0f;target[1]=point[1]*1000.0f+500.0f;
   if(distance357(player,target)>6250000.0){position[0]=target[0];position[1]=target[1];break;}
  }
 }
 }else found=1;
 return found;
}
