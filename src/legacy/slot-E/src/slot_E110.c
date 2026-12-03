typedef struct {int sector,count,other_sector,other_count;} EventResource;
extern EventResource _nStgEve[8][6],_nGateEve[8][6];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {unsigned char pad[928]; void *dw2_p3a0[20]; unsigned char dw2_pad_3f0[12]; void *dw2_p3fc[2]; unsigned char dw2_pad_404[4]; void *dw2_p408; unsigned char dw2_pad_40c[4]; void *dw2_p410; unsigned char dw2_pad_414[52]; void *dw2_p448[2]; unsigned char dw2_pad_450[4]; void *dw2_p454; unsigned char dw2_pad_458[4]; void *dw2_p45c; unsigned char dw2_pad_460[52]; void *dw2_p494[2]; unsigned char dw2_pad_49c[4]; void *dw2_p4a0; unsigned char dw2_pad_4a4[4]; void *dw2_p4a8; unsigned char dw2_pad_4ac[52]; void *dw2_p4e0[2]; unsigned char dw2_pad_4e8[4]; void *dw2_p4ec; unsigned char dw2_pad_4f0[4]; void *dw2_p4f4; unsigned char dw2_pad_4f8[52]; void *dw2_p52c[2]; unsigned char dw2_pad_534[4]; void *dw2_p538; unsigned char dw2_pad_53c[4]; void *dw2_p540; unsigned char dw2_pad_544[52]; void *dw2_p578[2]; unsigned char dw2_pad_580[4]; void *dw2_p584; unsigned char dw2_pad_588[4]; void *dw2_p58c; unsigned char dw2_pad_590[52]; void *dw2_p5c4[2]; unsigned char dw2_pad_5cc[4]; void *dw2_p5d0; unsigned char dw2_pad_5d4[4]; void *dw2_p5d8; unsigned char dw2_pad_5dc[216]; void *dw2_p6b4; unsigned char dw2_pad_6b8[64]; void *dw2_p6f8[5];void *stage[6],*gate[6];unsigned char pad2[0]; void *dw2_p73c[23];void *stage_other[6],*gate_other[6];unsigned char tail[0]; void *dw2_p7c8; void *dw2_p7cc; void *dw2_p7d0; unsigned char dw2_tail_7d4[44];} EventState;
#else
typedef struct {unsigned char pad[1804];void *stage[6],*gate[6];unsigned char pad2[92];void *stage_other[6],*gate_other[6];unsigned char tail[56];} EventState;
#endif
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
