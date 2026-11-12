extern int rand(void);
extern unsigned long long PART_BLU;
extern void init_tsuba(void*,void*);
extern void init_common_vu1_part(void*,void*,unsigned long long,int,float,float);
void effect_tsubazeri_part_light(void*a,void*b){if(rand()%6==1){init_tsuba(a,b);init_common_vu1_part(a,b,PART_BLU,1,1.15f,0.125f);}}
