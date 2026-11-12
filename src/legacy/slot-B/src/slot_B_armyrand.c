typedef struct ArmyRandom {unsigned char pad[0x284];int random;unsigned char tail[8];} ArmyRandom;
extern ArmyRandom maindata[2][12];
extern int rand(void);
void army_rand_set(void){int side,n;ArmyRandom*p=&maindata[0][0];for(side=0;side<2;side++)for(n=11;n>=0;n--,p++)p->random=rand()%100;}
