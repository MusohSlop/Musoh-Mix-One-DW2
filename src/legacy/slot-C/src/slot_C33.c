extern volatile struct {
    int state;
    unsigned char gap04[0x28];
    int field2c;
    unsigned char gap30[0x34];
    int message;
    unsigned char tail[0x30];
} Mc2Data;
extern const char *dirname;
extern int Mc2Chdir(int,const char*);
extern int MMcChDirSub(int);
extern int Mc2Mkdir(int,const char*);
extern int MMcMkDirSub(int);
extern void MusouMCardKPuts(void);
int MMcChDir(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2Chdir(phase,dirname);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: return MMcChDirSub(2);
        case 1: return MMcChDirSub(0);
        case 2: case 3: case 4: case 5: return MMcChDirSub(1);
        default: return 0;
        }
    }
    return 0;
}
int MMcMkdir(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    if (!phase) {
        Mc2Data.message=19;
        MusouMCardKPuts();
    }
    if (Mc2Data.field2c) {
        Mc2Data.state=24;
        return 0;
    }
    Mc2Mkdir(phase,dirname);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcMkDirSub(0);
        default: return 0;
        }
    }
    return 0;
}
