extern void g_kWindowCol(short,short);
extern int g_kPutNum(void *,char *,const short *,int);
int g_kPutNum3(void *font,char *digits,const short *style,int number){
 g_kWindowCol(style[4],style[5]);
 return g_kPutNum(font,digits,style,number);
}
