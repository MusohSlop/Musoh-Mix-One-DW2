#include "region.h"
/* France and Germany: the disc data after the European files starts 0xf2c / 0xe44 sectors later. */
#if DW2_REGION == DW2_REGION_FR
#define FRDE_SEC(n) ((n) + 0xf2c)
#elif DW2_REGION == DW2_REGION_DE
#define FRDE_SEC(n) ((n) + 0xe44)
#else
#define FRDE_SEC(n) (n)
#endif
#if DW2_REGION >= DW2_REGION_EU
#define EVE_COMMON_SECTOR FRDE_SEC(0xe4df)
#elif DW2_REGION >= DW2_REGION_US
#define EVE_COMMON_SECTOR 0xec76
#else
#define EVE_COMMON_SECTOR 60760
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[928]; void *dw2_p3a0[20]; char dw2_pad_3f0[12]; void *dw2_p3fc[2]; char dw2_pad_404[4]; void *dw2_p408; char dw2_pad_40c[4]; void *dw2_p410; char dw2_pad_414[52]; void *dw2_p448[2]; char dw2_pad_450[4]; void *dw2_p454; char dw2_pad_458[4]; void *dw2_p45c; char dw2_pad_460[52]; void *dw2_p494[2]; char dw2_pad_49c[4]; void *dw2_p4a0; char dw2_pad_4a4[4]; void *dw2_p4a8; char dw2_pad_4ac[52]; void *dw2_p4e0[2]; char dw2_pad_4e8[4]; void *dw2_p4ec; char dw2_pad_4f0[4]; void *dw2_p4f4; char dw2_pad_4f8[52]; void *dw2_p52c[2]; char dw2_pad_534[4]; void *dw2_p538; char dw2_pad_53c[4]; void *dw2_p540; char dw2_pad_544[52]; void *dw2_p578[2]; char dw2_pad_580[4]; void *dw2_p584; char dw2_pad_588[4]; void *dw2_p58c; char dw2_pad_590[52]; void *dw2_p5c4[2]; char dw2_pad_5cc[4]; void *dw2_p5d0; char dw2_pad_5d4[4]; void *dw2_p5d8; char dw2_pad_5dc[216]; void *dw2_p6b4; char dw2_pad_6b8[64];void *csv[5],*stages[6],*gates[6],*cameras[23],*stage_other[6],*gate_other[6];char pad2[0]; void *dw2_p7c8; char dw2_pad2_7cc[4];void *common;} EventData;
#else
typedef struct {char pad[1784];void *csv[5],*stages[6],*gates[6],*cameras[23],*stage_other[6],*gate_other[6];char pad2[8];void *common;} EventData;
#endif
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
