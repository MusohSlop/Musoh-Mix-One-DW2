extern void KWindowCentering(char *);
extern int KPutsMain(char *,int,int);
int KPuts(char *text){KWindowCentering(text);return KPutsMain(text,0,256);}
