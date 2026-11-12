typedef struct ArmyMorale {unsigned char unknown[0x270];short morale;unsigned char locked;unsigned char unknown_tail[0x1d];} ArmyMorale;
typedef struct MainMorale {ArmyMorale armies[2][12];unsigned char unknown_tail[0x120];} MainMorale;
extern MainMorale maindata;
extern void change_to_army_morale(int,int,int);
void change_army_morale(int side,int army,int amount){ArmyMorale *a=&maindata.armies[side][army];if(!a->locked)change_to_army_morale(side,army,a->morale+amount);}
int get_higer_morale(int side,int mask){int best=0,i;ArmyMorale *a=maindata.armies[side];for(i=0;i<12;i++,a++){if((mask>>i)&1)if(a->morale>=best)best=a->morale;}return best;}
