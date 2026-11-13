struct Point {unsigned char x,z;};
struct SearchNode {int distance;struct Point point;unsigned char visited,previous,state[8];};
struct Algorithm {int state[2],count,rest[17];};
extern struct SearchNode search_map_data[];
extern struct Algorithm algo_buff;
extern unsigned char mutual_dist_low[54][54],mutual_dist_high[54][54];
extern int check_between_wall(struct Point *,struct Point *,unsigned char);
extern int check_wall(struct Point *,struct Point *,unsigned char),rand(void);
static __inline__ int Step(unsigned first,unsigned last){if(first==last)return 0;return first<last?1:-1;}
static __inline__ int Direction(int *d){
 if(d[0]==0){if(d[1]==0)return 8;return d[1]>0?0:4;}
 if(d[0]>0){if(d[1]==0)return 2;return d[1]>0?1:3;}
 if(d[1]==0)return 6;return d[1]>0?7:5;
}
int get_shortest_root(struct Point *start,struct Point *end,struct Point *out,unsigned char *direction,unsigned char mode){
 struct Point path[2],point,trial;int delta[2];
 unsigned char (*distance)[54];struct SearchNode *node;
 int success=1,i,j,current,selected,best,steps,next;
 node=search_map_data;
 for(i=0;i<algo_buff.count+2;++i,++node){node->distance=255;node->visited=0;node->previous=0;}
 search_map_data[0].point.x=start->x;search_map_data[0].point.z=start->z;
 search_map_data[1].point.x=end->x;search_map_data[1].point.z=end->z;
 if(mode&1)distance=mutual_dist_low;else distance=mutual_dist_high;
 for(i=0;i<2;++i){
  for(j=0;j<algo_buff.count+2;++j){
   if(j>=i){int length=check_between_wall(&search_map_data[i].point,&search_map_data[j].point,mode);distance[j][i]=length;distance[i][j]=length;}
  }
 }
 selected=1;search_map_data[1].distance=0;
 do{
  current=selected;best=255;search_map_data[current].visited=1;
  node=search_map_data;
  for(i=0;i<algo_buff.count+2;++i,++node){
   if(node->visited)continue;
   if(distance[current][i]<255){
    int total=search_map_data[current].distance+distance[current][i];
    if(total<node->distance){node->distance=total;node->previous=current;}
    else if(total==node->distance){
     if(!(rand()&1)){node->previous=current;node->distance=search_map_data[current].distance+distance[current][i];}
    }
   }
   if(node->distance<best){best=node->distance;selected=i;}
  }
  if(selected==0)break;
  if(selected==current){success=0;break;}
 }while(1);
 if(success){
  current=0;steps=0;
  do{
   point.x=search_map_data[current].point.x;point.z=search_map_data[current].point.z;
   next=search_map_data[current].previous;
   do{
    int dx=Step(point.x,search_map_data[next].point.x),dz=Step(point.z,search_map_data[next].point.z);
    if(dx==0&&dz==0){current=next;break;}
    trial.x=point.x+dx;trial.z=point.z+dz;
    if(check_wall(&point,&trial,mode)&&dx&&dz){
     trial.x=point.x+dx;trial.z=point.z;
     if(check_wall(&point,&trial,mode)){dx=0;trial.x=point.x;trial.z=point.z+dz;}else dz=0;
    }
    point.x+=dx;point.z+=dz;
    path[steps].x=point.x;path[steps].z=point.z;++steps;
   }while(steps<2);
  }while(current!=1&&steps<2);
  if(steps==0){
   out->x=search_map_data[1].point.x;path[1].x=out->x;path[0].x=out->x;
   out->z=search_map_data[1].point.z;path[1].z=out->z;path[0].z=out->z;
  }else if(steps==1){
   out->x=path[0].x;out->z=path[0].z;
   path[1].x=path[0].x;path[1].z=path[0].z;
   path[0].x=search_map_data[0].point.x;path[0].z=search_map_data[0].point.z;
  }else{out->x=path[0].x;out->z=path[0].z;}
  if(direction&&(path[0].x!=path[1].x||path[0].z!=path[1].z)){
   delta[0]=path[1].x-path[0].x;delta[1]=path[1].z-path[0].z;*direction=Direction(delta);
  }
 }
 return success;
}
