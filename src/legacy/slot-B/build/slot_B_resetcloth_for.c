typedef struct{char p[0x80b0];int reset;} Cloth;
typedef struct{char p[0x3d4];Cloth*cloth[4];int count;} Human;
void ResetCloth__9CHumanObj(Human*self){int count=self->count,i;Cloth**p=self->cloth;for(i=0;i<count;i++){(*p)->reset=1;p++;}}
