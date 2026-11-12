typedef struct Main{unsigned char pad[0x3e10];int stat[6],level;}Main;
extern Main maindata;
extern int rand(void),abs(int);
int mem_lev_up(int score){int changed=0;if(maindata.level!=score/2000){int diff=score/2000-maindata.level;int i;for(i=0;i<abs(diff);i++){int j,count=0;for(j=0;j<6;j++){if(diff<0){if(maindata.stat[j]>0)count++;}else if(maindata.stat[j]<3)count++;}if(count){int pick,seen;changed=1;pick=rand()%count;seen=0;for(j=0;j<6;j++){if(maindata.stat[j]<3){if(diff<0){if(maindata.stat[j]>0){if(seen==pick){maindata.level--;maindata.stat[j]--;break;}seen++;}}else{if(seen==pick){maindata.level++;maindata.stat[j]++;break;}seen++;}}}}}}return changed;}
