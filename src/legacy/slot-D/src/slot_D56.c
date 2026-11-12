extern int fragRockNum;
extern int CheckFragRockTable(unsigned char);
extern void SetFragRockTable(unsigned char);
int GetFreeFragRockTable(void){int i;for(i=0;i<fragRockNum/5;i++){if(!CheckFragRockTable(i)){SetFragRockTable(i);return i;}}return -1;}
