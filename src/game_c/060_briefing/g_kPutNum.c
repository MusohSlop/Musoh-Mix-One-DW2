/* briefing.c: g_kPutNum */
typedef struct {int handles[50],used[50];} FontSlots;

typedef struct {
    short x, y, width, height;
} FontRect;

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
static inline int set_font(FontSlots *slots,const char *text,int x,int y,int width,int height,int center) {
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

static __inline__ int set_font_rect(FontSlots *slots,const char *text,const FontRect *rect,int center) {
    return set_font(slots,text,rect->x,rect->y,rect->width,rect->height,center);
}

static const char blank[] __attribute__((section(".sdata.number_blank")))=" ";
static const char minus[] __attribute__((section(".sdata.number_minus")))="\x81\x7c";
int g_kPutNum(FontSlots *slots, char *digits, const FontRect *rect, int value)
{
    char text[32];
    FontRect box;
    int n, i, j;

    n = value;
    if(n < 0)n = -n;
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
        g_strcat2(text, digits + (i + 1));
    }
    box.x = rect->x - rect->height;
    box.y = rect->y;
    box.width = rect->width + rect->height;
    box.height = rect->height;
    KWindowPutType(2);
    i = set_font_rect(slots, text, &box, 0);
    KWindowPutType(0);
    return i;
}
