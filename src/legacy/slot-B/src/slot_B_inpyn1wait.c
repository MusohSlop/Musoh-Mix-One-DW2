typedef struct {
    unsigned char prefix[0x1100];
    int active, two_choices, selected, result, wait, text_set;
    char text[256];
    unsigned char gap[8];
    int field1220,x,y;
    unsigned char gap122c[0x460];
    int clear[14];
} InpYN;
extern InpYN *iyncp;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *,int,__SIZE_TYPE__);
#else
extern void *memset(void *,int,unsigned int);
#endif
static __inline__ int open_one(const char *text,int x,int y,int wait)
{
    if (!iyncp->active) {
        int i;
        for (i=13;i>=0;i--) iyncp->clear[i]=0;
        iyncp->active=1;
        iyncp->two_choices=0;
        iyncp->selected=1;
        iyncp->result=0;
        iyncp->wait=wait;
        if (!iyncp->text_set) {
            unsigned int n=0;
            char *p=iyncp->text;
            iyncp->text_set=1;
            while (n<255 && *text) { *p=*text; n++; p++; text++; }
            *p=0;
        }
        iyncp->x=x;
        iyncp->y=y;
        iyncp->field1220=0;
    }
    return iyncp->result;
}


int InpYN1Wait(const char *text,int x,int y){return open_one(text,x,y,1);}
