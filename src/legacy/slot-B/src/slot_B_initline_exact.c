typedef struct FieldObjects {void *fobj;void *collision[4];void *vertex,*line,*uline;} FieldObjects;
extern FieldObjects fieldObj[16][16];
extern void *pLineListHead,*pLineListTail,*pLineHeapHead,*pLineHeap,*pULineListHead,*pULineListTail,*pUlHeapHead,*pUlHeap;
void InitLine(void){int row,column;for(row=0;row<16;row++)for(column=15;column>=0;column--)fieldObj[row][column].line=0;pLineListHead=0;pLineListTail=0;pLineHeapHead=0;pLineHeap=0;}
void InitULine(void){int row,column;for(row=0;row<16;row++)for(column=15;column>=0;column--)fieldObj[row][column].uline=0;pULineListHead=0;pULineListTail=0;pUlHeapHead=0;pUlHeap=0;}
