typedef struct PrintState {unsigned char pad[0x12e38];unsigned int flags,width;unsigned char tail[0xc090];} PrintState;
extern PrintState kc;
extern void*KanjiFont;
extern void*cd_read(char*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memset(void*,int,__SIZE_TYPE__);
#else
extern void*memset(void*,int,unsigned int);
#endif
extern void KPutsInitSub(void*,int);
extern void KPutsStandard(void);
void KPutsInit(void){KanjiFont=cd_read("kanji.bin",0);memset(&kc,0,0x1eed0);kc.width=420;kc.flags=0x40100;KPutsInitSub(&kc,2);KPutsInitSub((unsigned char*)&kc+0xbe0,0);KPutsInitSub((unsigned char*)&kc+0x12d40,1);KPutsStandard();}
