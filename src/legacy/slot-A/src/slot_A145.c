extern void KPutsTexPalInit(void),change_gulbufdata(int),read_mainsprt(void),InitVU(void),InitSound(int,int,int),LoadBankSet(int);
extern int *gVU1DmaChan;
void init_main_reload(int mode){switch(mode){case 0:KPutsTexPalInit();break;case 1:change_gulbufdata(1);read_mainsprt();KPutsTexPalInit();break;case 2:change_gulbufdata(1);read_mainsprt();KPutsTexPalInit();InitVU();*gVU1DmaChan&=~64;InitSound(0,0,0);LoadBankSet(0);break;}}
