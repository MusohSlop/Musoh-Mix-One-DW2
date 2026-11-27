#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define EVE_COMMON_SECTOR 0xe4df
#elif DW2_REGION >= DW2_REGION_US
#define EVE_COMMON_SECTOR 0xec76
#else
#define EVE_COMMON_SECTOR 60760
#endif
typedef struct {char pad[1784];void *csv[5],*stages[6],*gates[6],*cameras[23],*stage_other[6],*gate_other[6];char pad2[8];void *common;} EventData;
typedef struct {int sector,count;} Sector;
extern EventData _sMotEveData;
extern Sector _nCmnEveCsv[5],_nCmnEveCam[23];
extern void *sec_read(int,int);
extern void g_EventInitCinemaScope(void);
void g_ReadEventCommonData(void) {
 int i;Sector *sector;void **output;
 for(i=4;i>=0;i--)_sMotEveData.csv[i]=0;
 for(i=22;i>=0;i--)_sMotEveData.cameras[i]=0;
 for(i=0;i<6;i++){_sMotEveData.stages[i]=0;_sMotEveData.stage_other[i]=0;}
 for(i=0;i<6;i++){_sMotEveData.gates[i]=0;_sMotEveData.gate_other[i]=0;}
 for(i=0;i<5;i++)if(_nCmnEveCsv[i].count)_sMotEveData.csv[i]=sec_read(_nCmnEveCsv[i].sector,_nCmnEveCsv[i].count);
 for(i=0;i<23;i++)if(_nCmnEveCam[i].count)_sMotEveData.cameras[i]=sec_read(_nCmnEveCam[i].sector,_nCmnEveCam[i].count);
 _sMotEveData.common=sec_read(EVE_COMMON_SECTOR,2);
 g_EventInitCinemaScope();
}
