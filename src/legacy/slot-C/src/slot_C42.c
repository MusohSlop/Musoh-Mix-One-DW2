extern struct { unsigned char prefix[0x168c];int visible[14]; } *iyncp;
typedef struct {
    int enabled,unknown;
    int red0,green0,blue0,red1,green1,blue1,period,time;
} Blink;
extern int Kajyuu(int,int,int,int);
void InpYNPutAnimeBrink(int frame,unsigned int index,Blink *animation,unsigned long long *packet)
{
    int half,phase,first,red,green,blue;
    unsigned long long color;
    if (index>=14) return;
    if (!iyncp->visible[index]) return;
    if (!animation->enabled) return;
    half=animation->period/2;
    phase=animation->time<half?animation->time:animation->period-animation->time;
    first=half-phase;
    red=Kajyuu(animation->red0,first,animation->red1,phase);
    green=Kajyuu(animation->green0,first,animation->green1,phase);
    blue=Kajyuu(animation->blue0,first,animation->blue1,phase);
    color=(unsigned long long)red | 0x100000000ULL;
    color |= ((unsigned long long)blue<<16) | ((unsigned long long)green<<8);
    color |= 0x80000000ULL;
    packet[2]=color;
    packet[5]=color;
    packet[8]=color;
    packet[11]=color;
    animation->time=(animation->time+1)%(animation->period>0?animation->period:1);
}
