extern unsigned long long PART_RED;
extern void init_common_vu1_part(void*,void*,unsigned long long,int,float,float);
extern void init_hajiki(void*,void*);
void effect_hajiki_light(void*a,void*b){init_common_vu1_part(a,b,PART_RED,4,1.15f,0.125f);init_hajiki(a,b);}
