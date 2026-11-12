extern struct { int state;int rest[37]; } Mc2Data;
typedef struct { unsigned char bytes[8096]; } GameStatus;
extern GameStatus gstatus;
extern GameStatus *musou_loadp;
extern void OptionDataPreparation(void);
extern void InpYNClose(void);
extern void Mc2EndData(void);
void OptionMCardEnd(int unused,int load)
{
    if (load==1 && Mc2Data.state==81) {
        gstatus=*musou_loadp;
        OptionDataPreparation();
    }
    InpYNClose();
    Mc2EndData();
}
