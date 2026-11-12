typedef struct ArmyMorale {unsigned char unknown[0x270];short morale;unsigned char tail[0x1e];} ArmyMorale;
typedef struct MainMorale {ArmyMorale armies[2][12];unsigned char pad[0xe4];int timer;} MainMorale;
extern MainMorale maindata;
extern void change_army_morale(int,int,int);
void morale_auto_inclease(int side){if(!(maindata.timer%360)){int i;ArmyMorale*p=maindata.armies[side];for(i=0;i<12;i++,p++)if((p->morale+1)%100)change_army_morale(side,i,1);}}
