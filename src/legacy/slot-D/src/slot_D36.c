extern int rockSeTable[3];
int checkFreeSeId(void){int i;int *p=rockSeTable;for(i=0;i<3;i++,p++){if(!*p){*p=140;return 1;}}return 0;}
void calcFreeSeId(void){int i;int *p=rockSeTable;for(i=2;i>=0;i--,p++){if(*p>0)--*p;}}
