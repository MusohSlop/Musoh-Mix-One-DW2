extern int rand(void);
extern void effect_tsubazeri(void*,void*);
void effect_tsubazeri_part(void*a,void*b){if(rand()%8==1)effect_tsubazeri(a,b);}
