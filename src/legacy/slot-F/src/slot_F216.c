typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct { int mode;u8 rest[36]; } Display40;
extern u8 *_pgsDBuff;
extern int _bPCRTCBlur;
extern unsigned int _uiFrameNum;
void g_SetBlurPCRTC__Fi(int enable) {
    Display40 *p=(Display40 *)_pgsDBuff;
    _bPCRTCBlur=enable;
    {Display40*end=p+2;do{p->mode&=~1;p++;}while((int)p<(int)end);}
    _uiFrameNum=0;
    if(!enable) *(volatile u64 *)0x120000d0=0;
}
