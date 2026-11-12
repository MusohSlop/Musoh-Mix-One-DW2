typedef struct Progress {unsigned char pad[0x15f2],flag;unsigned char pad2[0x76d];int available[28];} Progress;
extern Progress gstatus;
int get_flag_num(void){int i,all=1,result;for(i=0;i<28;i++)if(!gstatus.available[i]){all=0;break;}if(!all)result=gstatus.flag;else result=3;return result;}
