typedef struct {int sector,count,other_sector,other_count;} EventResource;
extern EventResource _nStgEve[8][6],_nGateEve[8][6];
typedef struct {unsigned char pad[1804];void *stage[6],*gate[6];unsigned char pad2[92];void *stage_other[6],*gate_other[6];unsigned char tail[56];} EventState;
extern EventState _sMotEveData;
extern void *sec_read(int,int);
void g_ReadEventStageData(int stage) {
    int i;
    for(i=0;i<6;++i) {
        if(_nStgEve[stage][i].count)_sMotEveData.stage[i]=sec_read(_nStgEve[stage][i].sector,_nStgEve[stage][i].count);
        if(_nStgEve[stage][i].other_count)_sMotEveData.stage_other[i]=sec_read(_nStgEve[stage][i].other_sector,_nStgEve[stage][i].other_count);
    }
    for(i=0;i<6;++i) {
        if(_nGateEve[stage][i].count)_sMotEveData.gate[i]=sec_read(_nGateEve[stage][i].sector,_nGateEve[stage][i].count);
        if(_nGateEve[stage][i].other_count)_sMotEveData.gate_other[i]=sec_read(_nGateEve[stage][i].other_sector,_nGateEve[stage][i].other_count);
    }
}
