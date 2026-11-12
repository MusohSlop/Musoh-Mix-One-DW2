extern unsigned char fragRockTableState[5],fragPotTableState[5],fragBoxTableState[5];
void SetTableState(unsigned char type,int index){switch(type){case 0:fragBoxTableState[index]++;break;case 1:fragPotTableState[index]++;break;case 2:fragRockTableState[index]++;break;}}
