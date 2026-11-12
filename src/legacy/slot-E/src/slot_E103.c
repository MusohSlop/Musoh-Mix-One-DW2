typedef unsigned char u8;
extern u8 fragBoxTableState[5],fragPotTableState[5],fragRockTableState[5];
extern u8 fragBoxTable,fragPotTable,fragRockTable;
void ResetTableState(u8 type,int index) {
    switch(type) {
    case 0: if(--fragBoxTableState[index]==0)fragBoxTable&=~(1<<(index&15));break;
    case 1: if(--fragPotTableState[index]==0)fragPotTable&=~(1<<(index&15));break;
    case 2: if(--fragRockTableState[index]==0)fragRockTable&=~(1<<(index&15));break;
    }
}
