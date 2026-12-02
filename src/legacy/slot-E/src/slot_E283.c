#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void g_kWindowCol(int,int);   /* as defined */
#define g_kWindowCol(a,b) (g_kWindowCol)((short)(a),(short)(b))   /* the caller passes halfwords */
#else
extern void g_kWindowCol(short,short);
#endif
extern int g_kPutNum(void *,char *,const short *,int);
int g_kPutNum3(void *font,char *digits,const short *style,int number){
 g_kWindowCol(style[4],style[5]);
 return g_kPutNum(font,digits,style,number);
}
