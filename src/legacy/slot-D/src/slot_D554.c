struct PlayerData16 { unsigned char pad0[20]; short combo; unsigned char pad1[14]; unsigned char *stage; unsigned char pad2[8]; };
extern struct PlayerData16 gPlayerData;
extern unsigned char _byStgEfctWindMode,_byStgEfctFireMode;
extern int KComTimer,KComBackUp;
extern int g_GetWeatherType(void *);
extern void change_gulbufdata(int);
extern int StageClear(int);
void KCNT_MoveCombo(void){if(KComTimer>0){int combo,backup,test;KComTimer--;combo=gPlayerData.combo;test=combo<100;backup=99;if(test)backup=combo;KComBackUp=backup;}}
