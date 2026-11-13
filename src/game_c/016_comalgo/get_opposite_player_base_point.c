struct Def352{unsigned char pad[20];};
struct Unit352{float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer,hp,current,max;unsigned char team,moveMask,wait,moraleType,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];struct Def352*definition;};
struct Cell352{unsigned char departures[2],arrivals[2],pad[4],groups[2],units[2];int mask;};
extern struct Unit352 group_info[2][255];extern struct Cell352 map_info[256];extern unsigned char field_wall_data[33][33],block_data[80][80];
void get_opposite_player_base_point(struct Unit352*p,unsigned char*point){
 unsigned char start[2],base[2],pos[2];int delta[2],orientation=0,found;
 base[0]=point[0]*5;base[1]=point[1]*5;
 if(!(field_wall_data[point[0]*2][point[1]*2+1]&1)){start[0]=4;delta[0]=-1;start[1]=2;delta[1]=1;}
 else if(!(field_wall_data[point[0]*2+1][point[1]*2]&1)){start[0]=2;delta[0]=1;start[1]=4;delta[1]=-1;orientation=1;}
 else if(!(field_wall_data[point[0]*2+2][point[1]*2+1]&1)){start[0]=0;delta[0]=1;start[1]=2;delta[1]=1;}
 else{start[0]=2;delta[0]=1;start[1]=0;delta[1]=1;orientation=1;}
 found=0;
 if(orientation){
  int i,j;
  pos[1]=start[1];
  for(i=0;i<5;i++){
   pos[0]=start[0];
   for(j=0;j<5;j++){if(!(block_data[base[0]+pos[0]][base[1]+pos[1]]&1)){found=1;break;}pos[0]=(pos[0]+delta[0])%5;}
   if(found)break;pos[1]+=delta[1];
  }
 }else{
  int i,j;
  pos[0]=start[0];
  for(i=0;i<5;i++){
   pos[1]=start[1];
   for(j=0;j<5;j++){if(!(block_data[base[0]+pos[0]][base[1]+pos[1]]&1)){found=1;break;}pos[1]=(pos[1]+delta[1])%5;}
   if(found)break;pos[0]+=delta[0];
  }
 }
 if(found){p->bit=pos[0]*5+pos[1];p->dest[0]=point[0];p->dest[1]=point[1];p->target[0]=(base[0]+pos[0])*1000.0f+500.0f;p->target[1]=(base[1]+pos[1])*1000.0f+500.0f;}
}
