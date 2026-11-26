#include "region.h"
extern void LoadBankData(int,int);
#if DW2_REGION >= DW2_REGION_US
extern struct {char pad0[0x3e90];unsigned char map,scenario;char pad3e92[6];int side;} maindata;
extern unsigned char scenario_data[8][272];
extern int msnd_sonkenf_no;
#endif
void LoadBankSet(int mode)
{
    int i;
    if (mode==0) {
        LoadBankData(0,0); LoadBankData(1,0); LoadBankData(2,0); LoadBankData(3,0);
    } else if (mode==1) {
#if DW2_REGION >= DW2_REGION_US
        /* US: map 15 with the player's side led by officer 1 uses the second briefing voice set. */
        if (maindata.map==15 && scenario_data[maindata.scenario][maindata.side]==1) msnd_sonkenf_no=1;
        else msnd_sonkenf_no=0;
        LoadBankData(0,mode); LoadBankData(1,mode);
#else
        LoadBankData(0,1); LoadBankData(1,1);
#endif
    } else {
        for (i=0;i<7;i++) LoadBankData(i,mode);
    }
}
