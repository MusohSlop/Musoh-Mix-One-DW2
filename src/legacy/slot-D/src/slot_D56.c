extern int fragRockNum;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int CheckFragRockTable(int);   /* as defined */
#define CheckFragRockTable(i) (CheckFragRockTable)((unsigned char)(i))
#else
extern int CheckFragRockTable(unsigned char);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void SetFragRockTable(int);   /* as defined */
#define SetFragRockTable(i) (SetFragRockTable)((unsigned char)(i))
#else
extern void SetFragRockTable(unsigned char);
#endif
int GetFreeFragRockTable(void){int i;for(i=0;i<fragRockNum/5;i++){if(!CheckFragRockTable(i)){SetFragRockTable(i);return i;}}return -1;}
