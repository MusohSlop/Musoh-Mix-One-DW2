typedef unsigned int u32;
struct Display {u32 prefix[6];unsigned dx:12,dy:11,magh:4,magv:2,spare:3;u32 tail[3];};
extern struct Display *gpDBuffPtr;
void SetDisplayPosition(int x,int y)
{
    int i;
    struct Display *displays=gpDBuffPtr;
    x=x*4+636;
    y=y/2*2+50;
    for(i=0;i<2;++i) {
        displays[i].dx=x;
        displays[i].dy=y;
    }
}
