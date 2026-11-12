extern unsigned long long PART_YEL;
extern void init_common_vu1_part(void*,void*,unsigned long long,int,float,float);
extern void init_tsuba(void*,void*);
void effect_tsubazeri_light(void*a,void*b){init_common_vu1_part(a,b,PART_YEL,3,1.15f,0.18f);init_tsuba(a,b);}
