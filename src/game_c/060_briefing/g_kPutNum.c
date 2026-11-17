/* briefing.c: g_kPutNum */
typedef struct {int handles[50],used[50];} FontSlots;
extern void KWindowSetCentering(int);
extern void KWindowPos(int,int);
extern void KWindowSize(int,int);
extern void KWindowMojiSize(int);
extern int KPuts(const char *);
extern void KWindowPutType(int);
extern int g_strlen2(const char *);
extern void g_strcpy2(char *, const char *);
extern void g_strcat2(char *, const char *);
static inline int reserve_font(FontSlots *slots) {
    int i,result=-1;
    for(i=0;i<50;++i)if(!slots->used[i]) {result=i;slots->used[i]=1;break;}
    return result;
}
static inline int set_font(FontSlots *slots,const char *text,const short *rect,int center) {
    int x=rect[0],y=rect[1],width=rect[2],height=rect[3];
    int index;
    int *handle;
    if(!*text)return -1;
    index=reserve_font(slots);
    if(index<0)return -1;
    KWindowSetCentering(center);
    KWindowPos(x,y);
    KWindowSize(width,height);
    KWindowMojiSize(height);
    handle=&slots->handles[index];
    *handle=KPuts(text);
    return index;
}

static const char blank[] __attribute__((section(".sdata.number_blank")))=" ";
static const char minus[] __attribute__((section(".sdata.number_minus")))="\x81\x7c";
int g_kPutNum(FontSlots *slots, char *digits, const short *rect, int value)
{
    char text[32];
    short box[4];
    int n, i, j, result;

    n = -value;
    if(value>=0)n=value;
    i = g_strlen2(digits) - 1;
    do {
        digits[i--] += n % 10;
        n /= 10;
    } while (n > 0 && i >= 0);
    if (value >= 0) {
        for (; i >= 0; i--)
            digits[i] = ' ';
        g_strcpy2(text, blank);
        g_strcat2(text, digits);
    } else {
        for (j = 0; j <= i; j++)
            text[j] = ' ';
        text[j] = 0;
        g_strcat2(text, minus);
        g_strcat2(text, digits + i + 1);
    }
    box[0] = rect[0] - rect[3];
    box[1] = rect[1];
    box[2] = rect[2] + rect[3];
    box[3] = rect[3];
    KWindowPutType(2);
    result = set_font(slots, text, box, 0);
    KWindowPutType(0);
    return result;
}
