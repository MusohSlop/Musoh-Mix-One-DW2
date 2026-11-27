#include "region.h"
typedef struct {unsigned char pad[1784];void *common[5],*stage[6],*gate[6],*common_other[23],*stage_other[6],*gate_other[6];unsigned char tail[56];} EventState;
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
