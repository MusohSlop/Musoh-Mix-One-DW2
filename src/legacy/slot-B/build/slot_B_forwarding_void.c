typedef struct DamageInfo{unsigned char p[0x7c];void*attack;unsigned char p1[0x120];float position[4];}DamageInfo;
extern void set_damage0(DamageInfo*,DamageInfo*,void*,float*);
void set_damage(DamageInfo*source,DamageInfo*target){set_damage0(source,target,source->attack,source->position);}
void set_damage2(DamageInfo*source,DamageInfo*target,void*attack){set_damage0(source,target,attack,source->position);}
extern int SetArrow2(float*position,void*matrix,void*owner,int mode);
void SetArrow(float*position,void*matrix,void*owner){SetArrow2(position,matrix,owner,0);}
