#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the event data at its x86-64 offsets, as slot_E116 (the US copy of this unit) has them */
typedef struct {unsigned char pad[928]; void *dw2_p3a0[20]; unsigned char dw2_pad_3f0[12]; void *dw2_p3fc[2]; unsigned char dw2_pad_404[4]; void *dw2_p408; unsigned char dw2_pad_40c[4]; void *dw2_p410; unsigned char dw2_pad_414[52]; void *dw2_p448[2]; unsigned char dw2_pad_450[4]; void *dw2_p454; unsigned char dw2_pad_458[4]; void *dw2_p45c; unsigned char dw2_pad_460[52]; void *dw2_p494[2]; unsigned char dw2_pad_49c[4]; void *dw2_p4a0; unsigned char dw2_pad_4a4[4]; void *dw2_p4a8; unsigned char dw2_pad_4ac[52]; void *dw2_p4e0[2]; unsigned char dw2_pad_4e8[4]; void *dw2_p4ec; unsigned char dw2_pad_4f0[4]; void *dw2_p4f4; unsigned char dw2_pad_4f8[52]; void *dw2_p52c[2]; unsigned char dw2_pad_534[4]; void *dw2_p538; unsigned char dw2_pad_53c[4]; void *dw2_p540; unsigned char dw2_pad_544[52]; void *dw2_p578[2]; unsigned char dw2_pad_580[4]; void *dw2_p584; unsigned char dw2_pad_588[4]; void *dw2_p58c; unsigned char dw2_pad_590[52]; void *dw2_p5c4[2]; unsigned char dw2_pad_5cc[4]; void *dw2_p5d0; unsigned char dw2_pad_5d4[4]; void *dw2_p5d8; unsigned char dw2_pad_5dc[216]; void *dw2_p6b4; unsigned char dw2_pad_6b8[64];void *common[5],*stage[6],*gate[6],*common_other[23],*stage_other[6],*gate_other[6];unsigned char tail[0]; void *dw2_p7c8; void *dw2_p7cc; void *dw2_p7d0; unsigned char dw2_tail_7d4[44];} EventState;
#else
typedef struct {unsigned char pad[1784];void *common[5],*stage[6],*gate[6],*common_other[23],*stage_other[6],*gate_other[6];unsigned char tail[56];} EventState;
#endif
extern EventState _sMotEveData;
extern unsigned char _ucCmnSelCam[28];
void *g_GetEventDataPtr(int index,int type,int character,int special) {
    switch(type) {
    case 0:
        if(index<5)return _sMotEveData.common[index];
        if(index<11) {index-=5;return _sMotEveData.stage[index];}
        index-=11;return _sMotEveData.gate[index];
    case 1:
        if(index==0) {
            if(special)return _sMotEveData.common_other[21];
            return _sMotEveData.common_other[_ucCmnSelCam[character]+5];
        }
        if(index<5)return _sMotEveData.common_other[index];
        if(index<11) {index-=5;return _sMotEveData.stage_other[index];}
        index-=11;return _sMotEveData.gate_other[index];
    }
#if DW2_REGION >= DW2_REGION_EU
    return 0;
#endif
}
