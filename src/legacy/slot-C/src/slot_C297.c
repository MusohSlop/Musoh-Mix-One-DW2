extern volatile struct {
    int state, pending, retries, command, result, port, slot, type, free_count, formatted, handle, field2c;
    int first[5], second[5], free_true;
    void *work;
    int fields60[6];
    int enabled,x,y,width,height,margin,bottom,edge;
} Mc2Data;
extern void *memalign(unsigned int,unsigned int);
void MusouMCardGameStartInit(void)
{
    int i;
    if (!Mc2Data.work) Mc2Data.work=memalign(64,0x6800);
    Mc2Data.state=0;
    Mc2Data.field2c=0;
    for (i=0;i<5;i++) {
        Mc2Data.first[i]=0;
        Mc2Data.second[i]=0;
    }
    Mc2Data.free_true=0;
    Mc2Data.enabled=0;
    Mc2Data.x=16;
    Mc2Data.y=300;
    Mc2Data.width=64;
    Mc2Data.height=320;
    Mc2Data.margin=64;
    Mc2Data.bottom=196;
    Mc2Data.edge=236;
}

void MCardInitGame(void)
{
    int i;
    if (!Mc2Data.work) Mc2Data.work=memalign(64,0x6800);
    Mc2Data.state=0;
    Mc2Data.field2c=0;
    for (i=0;i<5;i++) {
        Mc2Data.first[i]=0;
        Mc2Data.second[i]=0;
    }
    Mc2Data.free_true=0;
    Mc2Data.enabled=0;
    Mc2Data.x=16;
    Mc2Data.y=300;
    Mc2Data.width=64;
    Mc2Data.height=320;
    Mc2Data.margin=64;
    Mc2Data.bottom=196;
    Mc2Data.edge=236;
}
