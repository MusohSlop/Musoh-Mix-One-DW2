#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char p[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_p_4068[4]; void *dw2_p406c[4098]; char dw2_p_8074[4]; void *dw2_p8078[4]; char dw2_p_8088[4]; void *dw2_p808c[2]; char dw2_p_8094[4]; void *dw2_p8098[2]; char dw2_p_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_p_80a4[12];int reset;} Cloth;
#else
typedef struct{char p[0x80b0];int reset;} Cloth;
#endif
typedef struct{char p[0x3d4];Cloth*cloth[4];int count;} Human;
void ResetCloth__9CHumanObj(Human*self){int count=self->count,i;Cloth**p=self->cloth;for(i=0;i<count;i++){(*p)->reset=1;p++;}}
