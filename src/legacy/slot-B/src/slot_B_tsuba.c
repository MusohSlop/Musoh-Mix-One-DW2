extern unsigned long long PART_YEL;
extern void init_common_vu1_part(void*,void*,unsigned long long,int,float,float);
extern void init_tsuba(void*,void*);
extern void init_tsuba_poli(void*);
void effect_tsubazeri(void*a,void*b){init_common_vu1_part(a,b,PART_YEL,6,1.15f,0.18f);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba_poli(a);init_tsuba(a,b);}
