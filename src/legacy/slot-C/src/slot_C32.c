extern volatile struct { int state;int rest[37]; } Mc2Data;
extern int Mc2GetDir(int);
extern int MMcSizeChkSub(int);
int MMcSizeChk(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetDir(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: return MMcSizeChkSub(0);
        case 1: break;
        case 2: case 3: case 4: case 5: return MMcSizeChkSub(1);
        default: return 0;
        }
    }
    return 0;
}
