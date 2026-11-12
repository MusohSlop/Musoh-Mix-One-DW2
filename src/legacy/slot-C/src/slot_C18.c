extern void LoadBankData(int,int);
void LoadBankSet(int mode)
{
    int i;
    if (mode==0) {
        LoadBankData(0,0); LoadBankData(1,0); LoadBankData(2,0); LoadBankData(3,0);
    } else if (mode==1) {
        LoadBankData(0,1); LoadBankData(1,1);
    } else {
        for (i=0;i<7;i++) LoadBankData(i,mode);
    }
}
