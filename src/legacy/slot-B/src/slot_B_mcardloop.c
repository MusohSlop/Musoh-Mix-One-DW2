extern unsigned char *ocp;
extern void Mc2InitWorkBuffer(void);
extern void Mc2ArgStartInit(void);
extern void MusouMCardKPutsEria(int,int,int,int,int,int,int,int,int);
extern int wait_vsync(void);
extern void OptionMCardCommonPut(int);
extern int MemoryCardProcess(int);
extern void OptionAnimeBackElastic(int);
extern void OptionAnimeCommandMsg(int);
extern void OptionVifTrans(int);
extern void InpYNVifTrans(int);
extern void KPutsVifTrans(void);
extern void kSndWrapFlush(int);
extern void OptionMCardEnd(int,int);
void OptionMCardLoop(int frame,int mode)
{
    int done;
    int card_mode=mode;
    int first;
    Mc2InitWorkBuffer();
    Mc2ArgStartInit();
    MusouMCardKPutsEria(0,0,16,300,64,320,64,196,236);
    first=0;
    do {
        if (first) frame=wait_vsync();
        else first=1;
        OptionMCardCommonPut(frame);
        done=MemoryCardProcess(card_mode);
        OptionAnimeBackElastic(frame);
        OptionAnimeCommandMsg(frame);
        (*(int *)(ocp+0x38d74))++;
        OptionVifTrans(frame);
        InpYNVifTrans(frame);
        KPutsVifTrans();
        kSndWrapFlush(1);
    } while (!done);
    OptionMCardEnd(frame,card_mode);
}
