extern "C" int rand();
struct Opening327{int f[50];};
extern "C" void MakeRandomStageInfo__FP13_SOpeningInfo(Opening327*s){
 int eligible[7];int i;for(i=6;i>=0;i--)eligible[i]=0;eligible[2]=1;int count=1;
 for(i=0;i<7;i++){
  if(eligible[i])continue;
  if(count==4)continue;
  if(4-count==7-i){eligible[i]=1;count++;}
  else if(rand()<0x7fffffff/2){eligible[i]=1;count++;}
 }
 do{switch(rand()%19){
case 0:case 7:case 12:case 17:s->f[1]=55;break;
case 1:s->f[1]=56;break;
case 3:case 8:case 13:s->f[1]=58;break;
case 4:case 9:case 14:s->f[1]=59;break;
case 5:case 10:case 15:s->f[1]=60;break;
case 2:case 6:case 11:case 16:case 18:s->f[1]=61;break;
 }}while(!eligible[s->f[1]-55]);
 do{switch(rand()%15){
case 0:case 6:case 10:s->f[6]=55;break;
case 1:s->f[6]=56;break;
case 3:case 7:case 11:case 14:s->f[6]=58;break;
case 2:case 4:case 8:case 12:s->f[6]=59;break;
case 5:case 9:case 13:s->f[6]=60;break;
 }}while(!eligible[s->f[6]-55]);
 do{switch(rand()%15){
case 0:case 6:case 10:s->f[10]=55;break;
case 1:s->f[10]=56;break;
case 3:case 7:case 11:s->f[10]=58;break;
case 4:case 8:case 12:case 14:s->f[10]=59;break;
case 2:case 5:case 9:case 13:s->f[10]=60;break;
 }}while(!eligible[s->f[10]-55]);
 s->f[15]=57;
 do{switch(rand()%8){
case 0:case 4:s->f[19]=56;break;
case 1:case 5:s->f[19]=58;break;
case 2:case 6:s->f[19]=59;break;
case 3:case 7:s->f[19]=60;break;
 }}while(!eligible[s->f[19]-55]);
 do{switch(rand()%8){
case 0:case 4:s->f[37]=56;break;
case 1:case 5:s->f[37]=58;break;
case 2:case 6:s->f[37]=59;break;
case 3:case 7:s->f[37]=60;break;
 }}while(!eligible[s->f[37]-55]);
 do{switch(rand()%6){
case 0:s->f[49]=55;break;
case 1:s->f[49]=56;break;
case 2:s->f[49]=58;break;
case 3:s->f[49]=59;break;
case 4:s->f[49]=60;break;
case 5:s->f[49]=61;break;
 }}while(!eligible[s->f[49]-55]);
}
