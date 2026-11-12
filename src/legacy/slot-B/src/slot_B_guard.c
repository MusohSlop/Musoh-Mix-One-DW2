extern unsigned long long PART_GRE;
extern void init_common_vu1_part(void*,void*,unsigned long long,int,float,float);
extern void init_gurd(void*,void*);
void effect_gurd(void*a,void*b){init_common_vu1_part(a,b,PART_GRE,8,1.4f,0.18f);init_gurd(a,b);}
