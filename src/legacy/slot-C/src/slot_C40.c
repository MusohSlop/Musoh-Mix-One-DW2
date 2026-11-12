typedef struct { unsigned long long words[252]; } DialogBlock;
typedef struct {
    unsigned char prefix[0x140];
    DialogBlock first,second;
    unsigned char tail[0x5d0];
} Dialog;
extern Dialog *iyncp;
extern void *memalign(unsigned int,unsigned int);
extern void *memset(void*,int,unsigned int);
extern void KPutsInitSub(void*,int);
extern void IYNMake(int,int,int,int,int);
void InpYNInit(void)
{
    unsigned int i;
    iyncp=memalign(16,sizeof(Dialog));
    memset(iyncp,0,sizeof(Dialog));
    KPutsInitSub(iyncp,5);
    KPutsInitSub((unsigned char *)iyncp+0xa0,1);
    for (i=0;i<14;i++) IYNMake(0,i,0,0,0);
    iyncp->second=iyncp->first;
}
