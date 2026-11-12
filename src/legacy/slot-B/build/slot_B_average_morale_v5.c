typedef struct ArmyAverage {unsigned char unknown[0x258];int field_258;unsigned char unknown1[0x14];short morale;unsigned char unknown_tail[0x1e];} ArmyAverage;
typedef struct MainAverage {ArmyAverage armies[2][12];unsigned char unknown[0xd8];int average[2];unsigned char unknown_tail[0x40];} MainAverage;
extern MainAverage maindata;
void calc_total_morale(void){int side;for(side=0;side<2;side++){int n,count=0;maindata.average[side]=0;for(n=0;n<12;n++){if(maindata.armies[side][n].field_258<255){maindata.average[side]+=maindata.armies[side][n].morale;count++;}}maindata.average[side]/=count;}}
