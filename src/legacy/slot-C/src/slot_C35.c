extern struct {
    volatile int state;
    unsigned char gap04[0x60];
    int message;
    unsigned char gap68[0x10];
    volatile int language;
    unsigned char gap7c[0x14];
    volatile int x,y;
} Mc2Data;
extern struct { const char *text[26]; } mcmsg[2];
extern int Mc2GetInfo(int);
extern void InpYnReset(void);
extern int InpYN2Wait(const char*,int,int,int);
extern int MMcCardChkSub(int,int);
extern void MusouMCardKPuts(void);
int MMcLoadInp(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetInfo(phase);
    switch (phase) {
    case 0:
        switch (result) {
        case 0: return 0;
        case 1:
            InpYnReset();
            InpYN2Wait(mcmsg[Mc2Data.language].text[17],Mc2Data.x,Mc2Data.y,2);
            Mc2Data.message=12;
            MusouMCardKPuts();
            return 0;
        case 2: case 3: case 4: case 5: break;
        default: return 0;
        }
        break;
    case 1: break;
    case 2:
        switch (result) {
        case 0: return 0;
        case 1: return MMcCardChkSub(1,result);
        case 2: case 3: case 4: case 5: break;
        default: return 0;
        }
    }
    return 0;
}
