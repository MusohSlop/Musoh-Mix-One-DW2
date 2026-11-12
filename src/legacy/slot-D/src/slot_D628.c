typedef unsigned long long u64;
extern int TitleStartDisp;
extern volatile u64 pad_tr,pad_data;extern u64 TitlePadDataTable[8];
extern const u64 TitleUrawazaPad[8][8];
extern void (*TitleUrawazaSetFunc[8])(void);
extern void msSeOnMenu(int,int);
void TITLE_CheckUrawazaPad(void){
 int i,j,ok;
 if(TitleStartDisp)return;
 if(!pad_tr)return;
 for(j=7;j>0;j--)TitlePadDataTable[j]=TitlePadDataTable[j-1];
 TitlePadDataTable[0]=pad_data;
 for(i=0;i<8;i++){
  ok=1;
  for(j=0;j<8;j++)if(TitleUrawazaPad[i][j]!=TitlePadDataTable[j]){ok=0;break;}
  if(ok){msSeOnMenu(10,112);TitleUrawazaSetFunc[i]();{int k;for(k=7;k>=0;k--)TitlePadDataTable[k]=0;}break;}
 }
}
