extern void init_gurd(void*,void*);
extern void init_charge(void*);
extern void init_charge_part(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void init_ef_smoke(void*,float,unsigned short,unsigned short,unsigned short,unsigned short);   /* as defined: the scale first */
#define init_ef_smoke(p,a,b,c,d,s) (init_ef_smoke)(p,s,a,b,c,d)
#else
extern void init_ef_smoke(void*,unsigned short,unsigned short,unsigned short,unsigned short,float);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void init_ef_sibuki(void*,float,unsigned short,unsigned short,unsigned short,unsigned short);   /* as defined: the scale first */
#define init_ef_sibuki(p,a,b,c,d,s) (init_ef_sibuki)(p,s,a,b,c,d)
#else
extern void init_ef_sibuki(void*,unsigned short,unsigned short,unsigned short,unsigned short,float);
#endif
extern void KCNT_SetCombo(void);
extern void KPutsSeatColor(int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC, HIT SPARKS FOR EVERYONE (set_damage0): the full guard effect */
extern int dw2_mod_sparks;extern void effect_gurd(void*,void*);
void effect_gurd_light(void*a,void*b){if(dw2_mod_sparks){effect_gurd(a,b);return;}init_gurd(a,b);}
#else
void effect_gurd_light(void*a,void*b){init_gurd(a,b);}
#endif
void effect_charge(void*p){init_charge(p);}
void effect_rambu_part(void*p){init_charge_part(p);}
void effect_charge_part(void*p){init_charge_part(p);init_charge_part(p);}
void effect_smoke(void*p,unsigned short a,unsigned short b,unsigned short c,unsigned short d,float scale){init_ef_smoke(p,a,b,c,d,scale);}
void effect_sibuki(void*p,unsigned short a,unsigned short b,unsigned short c,unsigned short d,float scale){init_ef_sibuki(p,a,b,c,d,scale);}
void combo_disp_start(void){KCNT_SetCombo();}
void KPutsBCol(int slot,int color){KPutsSeatColor(slot,color);}
