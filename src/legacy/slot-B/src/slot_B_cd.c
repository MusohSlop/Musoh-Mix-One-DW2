extern int gDataSector[2];
extern volatile int gSecReadListNow;
extern volatile int gSecReadListCnt;
int GetFileSector(int index) { return gDataSector[index]; }
void StartSectorReadList(void) { gSecReadListNow = 0; }
int CheckSectorReadList(void) { return gSecReadListCnt <= gSecReadListNow; }
