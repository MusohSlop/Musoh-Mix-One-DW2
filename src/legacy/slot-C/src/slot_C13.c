extern struct { volatile int state; int rest[37]; } Mc2Data;
extern int Mc2ExtSysMakeOpen(int);
extern int MMcOpenSub(int);
extern int Mc2Seek(int,int,int);
extern int Mc2ExtSysMakeWrite(int);
extern int Mc2Close(int);
extern int Mc2ExtIcoMakeOpen(int);
extern int Mc2ExtIcoMakeWrite(int);
extern int Mc2ExtIcoMakeClose(int);
extern int Mc2ExtGameMakeOpen(int);
extern int Mc2ExtGameMakeWrite(int);
extern int Mc2ExtGameMakeClose(int);
int MMcSaveSys0(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtSysMakeOpen(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(4);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveSys1(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Seek(phase, 0, 0);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(5);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveSys2(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtSysMakeWrite(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(6);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveSys3(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Close(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(7);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveIco0(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtIcoMakeOpen(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(8);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveIco1(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Seek(phase, 0, 0);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(9);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveIco2(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtIcoMakeWrite(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(10);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveIco3(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtIcoMakeClose(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(11);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveGame0(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameMakeOpen(phase);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(12);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveGame1(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Seek(phase, 0, 0);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(13);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveGame2(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameMakeWrite(phase);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(14);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveGame3(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameMakeClose(phase);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: return MMcOpenSub(15);
        default: return 0;
        }
    }
    return 0;
}
