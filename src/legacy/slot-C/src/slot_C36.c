extern volatile struct { int state;int rest[37]; } Mc2Data;
extern int (*mmc_func02[27])(int);
int MemoryCardProcessGame(unsigned int input)
{
    int result;
    if (input<3) return 2;
    result=0;
    if (Mc2Data.state<81) {
        if (mmc_func02[Mc2Data.state/3]) result=mmc_func02[Mc2Data.state/3](input);
        else Mc2Data.state=(Mc2Data.state/3+1)*3;
    }
    if (result<0) return 2;
    return Mc2Data.state==81;
}
