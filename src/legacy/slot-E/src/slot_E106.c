typedef unsigned char u8;
extern void *pMobjHead,*pMobjTail,*pMovingMobj;
extern float shipSpeed;
extern unsigned long long eventTable;
extern int eventInitFlag;
extern u8 fragBoxTable,fragPotTable,fragRockTable;
extern u8 fragBoxTableState[5],fragPotTableState[5],fragRockTableState[5];
extern int rockSeTable[3];
void InitMobjList(void) {
    int i;
    pMobjHead=0;pMobjTail=0;eventTable=0;shipSpeed=0;
    eventInitFlag=0;fragRockTable=0;fragPotTable=0;fragBoxTable=0;pMovingMobj=0;
    for(i=0;i<5;++i) {fragRockTableState[i]=0;fragPotTableState[i]=0;fragBoxTableState[i]=0;}
    for(i=2;i>=0;--i)rockSeTable[i]=0;
}
