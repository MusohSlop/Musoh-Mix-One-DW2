extern struct {
    unsigned char prefix[8];
    union { int word; struct { unsigned short slot; short seat; } parts; } text;
    unsigned char rest[0xa04];
} situation_data;
extern int KPutsR2LChk(int);
extern void KPutsSeatFlagChg(int,int);
extern void KPutsFade(int,int,int);
extern void KPutsSeatFade(int,int,int);
void kanji_not_disp(int mode)
{
    if (situation_data.text.word != 0x40100) {
        int state=KPutsR2LChk(situation_data.text.word);
        if (state==0 || state==3) {
            KPutsSeatFlagChg(situation_data.text.parts.seat,mode);
        } else {
            KPutsFade(situation_data.text.parts.slot,mode,1);
            KPutsSeatFade(situation_data.text.parts.seat,mode,1);
        }
    }
}
void kanji_fade(int mode)
{
    if (situation_data.text.word != 0x40100) {
        int state=KPutsR2LChk(situation_data.text.word);
        if (state==0 || state==3) {
            KPutsSeatFlagChg(situation_data.text.parts.seat,mode);
        } else {
            KPutsFade(situation_data.text.parts.slot,mode,30);
            KPutsSeatFade(situation_data.text.parts.seat,mode,30);
        }
    }
}
