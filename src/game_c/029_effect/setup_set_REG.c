#include "029_effect.h"
typedef struct GsRegSet {u32 vif[4];u64 tag[2];u64 data,addr;} GsRegSet;
extern u64 aREGSET_TAG[2],REGSET_TAG[2],REGSET_TAG_EOP[2];
extern u128 WaitVU[3],DtheRegON[3],DtheRegOFF[3],EndOfPacket[3];
extern int SetAlphaEnv(u64 *reg,int mode,unsigned char a,unsigned char b,int c);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register packets' VIF quadwords and GIF tags are not written; their recorders (d2s_ref_env,
   d2s_ref_reg_as, the effects' d2_ad calls) read the (value, address) pairs after them */
#define ALPHA(x,mode) \
 SetAlphaEnv((u64 *)&(x)[2],mode,128,128,1);
static __inline__ void setup_reg(GsRegSet *p, u64 data, u64 address)
{
    p->data = data;
    p->addr = address;
}
#define REG(x,tg,d,a) setup_reg((GsRegSet *)(x),d,a);
#define REGV(x,tg,d,a,v) setup_reg((GsRegSet *)(x),d,a);
#else
#define ALPHA(x,mode) \
 ((GsRegSet *)(x))->vif[0]=0;((GsRegSet *)(x))->vif[1]=0;((GsRegSet *)(x))->vif[2]=0;((GsRegSet *)(x))->vif[3]=0x50000005; \
 ((GsRegSet *)(x))->tag[0]=aREGSET_TAG[0];((GsRegSet *)(x))->tag[1]=aREGSET_TAG[1]; \
 SetAlphaEnv((u64 *)&(x)[2],mode,128,128,1);
static __inline__ void setup_reg(GsRegSet *p, u64 *tag, u64 data, u64 address, u32 vif)
{
    p->vif[0] = vif;
    p->vif[1] = 0;
    p->vif[2] = 0;
    p->vif[3] = 0x50000002;
    p->tag[0] = tag[0];
    p->tag[1] = tag[1];
    p->data = data;
    p->addr = address;
}
#define REG(x,tg,d,a) setup_reg((GsRegSet *)(x),tg,d,a,0);
#define REGV(x,tg,d,a,v) setup_reg((GsRegSet *)(x),tg,d,a,v);
#endif
void setup_set_REG(void)
{
 ALPHA(SheetAlphaADD1,1)
 ALPHA(SheetAlphaADD2,2)
 ALPHA(SheetAlphaSUB,3)
 ALPHA(SheetAlphaOff,0)
 REG(TestReg,REGSET_TAG,0x51001,0x48)
 REG(TestRegNoAlpha,REGSET_TAG,0x5000d,0x48)
 REG(Tex1RegOn,REGSET_TAG,0x61,0x15)
 REG(Tex1RegOff,REGSET_TAG,1,((GsRegSet *)Tex1RegOn)->addr)
 REG(&ClampRegOff,REGSET_TAG,5,9)
 REG(EffDimxReg,REGSET_TAG,0x2121121221211212ULL,0x44)
 REG(EffDimxRegD,REGSET_TAG,0x1213030212130302ULL,0x44)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 ((GsRegSet *)RetDimxReg)->addr=0x44;
#else
 ((GsRegSet *)RetDimxReg)->vif[0]=0;((GsRegSet *)RetDimxReg)->vif[1]=0;((GsRegSet *)RetDimxReg)->vif[2]=0;((GsRegSet *)RetDimxReg)->vif[3]=0x50000002;
 ((GsRegSet *)RetDimxReg)->tag[0]=REGSET_TAG[0];((GsRegSet *)RetDimxReg)->tag[1]=REGSET_TAG[1];((GsRegSet *)RetDimxReg)->addr=0x44;
#endif
 REG(DtheRegON,REGSET_TAG,1,0x45)
 REG(DtheRegOFF,REGSET_TAG,0,0x45)
 REGV(WaitVU,REGSET_TAG,1,0x45,0x11000000)
 REG(EndOfPacket,REGSET_TAG_EOP,0,0x44)
}
