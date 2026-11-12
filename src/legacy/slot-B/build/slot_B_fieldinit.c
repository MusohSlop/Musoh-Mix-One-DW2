typedef struct FieldObjects {void *fobj;void *collision[4];void *vertex,*line,*uline;} FieldObjects;
extern FieldObjects fieldObj[16][16];
extern void *pFobjHeapHead,*pFobjHeap,*pLineListHead,*pLineListTail,*pLineHeapHead,*pLineHeap,*pULineListHead,*pULineListTail,*pUlHeapHead,*pUlHeap,*pCobjHead,*pCobjTail;
void InitFobject(void){int row,column;for(row=0;row<16;row++){FieldObjects *p=fieldObj[row];for(column=15;column>=0;column--,p++){p->fobj=0;p->vertex=0;}}pFobjHeapHead=0;pFobjHeap=0;}
void InitLine(void){int row,column;for(row=0;row<16;row++){FieldObjects *p=&fieldObj[row][15];for(column=15;column>=0;column--,p--)p->line=0;}pLineListHead=0;pLineListTail=0;pLineHeapHead=0;pLineHeap=0;}
void InitULine(void){int row,column;for(row=0;row<16;row++){FieldObjects *p=&fieldObj[row][15];for(column=15;column>=0;column--,p--)p->uline=0;}pULineListHead=0;pULineListTail=0;pUlHeapHead=0;pUlHeap=0;}
void InitCobject(void){int row,column,i;pCobjHead=0;pCobjTail=0;for(row=0;row<16;row++)for(column=0;column<16;column++)for(i=3;i>=0;i--)fieldObj[row][column].collision[i]=0;}
