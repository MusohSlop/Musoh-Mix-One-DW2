extern unsigned long long *gulTexData,*gulClutData;
extern void*cd_read(char*,int);
extern void load_color(void*,int,unsigned long long);
extern void free(void*);
void KPutsTexPalInit(void){void*data=cd_read("knjpal.clt",0);unsigned long long tex=(((gulTexData[8]>>6)|0x80100006a9440000ULL)&0xfff8001fffffffffULL)|((gulClutData[0x460]>>6)<<37);load_color(data,280,tex);free(data);}
