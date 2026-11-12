extern volatile struct {
    int state;
    unsigned char gap04[0x60];
    int message;
    unsigned char gap68[0x10];
    int language;
    unsigned char gap7c[0x14];
    int x,y;
} Mc2Data;
extern struct { const char *text[26]; } mcmsg[2];
extern int Mc2GetInfo(int);
extern void InpYnReset(void);
extern int InpYN2Wait(const char*,int,int,int);
extern int MMcCardChkSub(int,int);
int MMcFormatInp(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetInfo(phase);
    switch (phase) {
    case 0:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5:
            InpYnReset();
            InpYN2Wait(mcmsg[Mc2Data.language].text[14],Mc2Data.x,Mc2Data.y,2);
            return 0;
        default: return 0;
        }
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcCardChkSub(3,result);
        default: return 0;
        }
    }
    return 0;
}

int MMcCreateInp(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetInfo(phase);
    switch (phase) {
    case 0:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5:
            InpYnReset();
            InpYN2Wait(mcmsg[Mc2Data.language].text[15],Mc2Data.x,Mc2Data.y,2);
            return 0;
        default: return 0;
        }
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcCardChkSub(4,result);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveInp(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetInfo(phase);
    switch (phase) {
    case 0:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5:
            InpYnReset();
            InpYN2Wait(mcmsg[Mc2Data.language].text[16],Mc2Data.x,Mc2Data.y,2);
            return 0;
        default: return 0;
        }
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcCardChkSub(5,result);
        default: return 0;
        }
    }
    return 0;
}
