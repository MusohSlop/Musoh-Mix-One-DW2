#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct DamageInfo{unsigned char p[__SIZEOF_POINTER__ == 8 ? 0x88 : 0x7c];void*attack;unsigned char p1[__SIZEOF_POINTER__ == 8 ? 0x140 : 0x120];float position[4];}DamageInfo;   /* (64-bit: the unit's frame at 0x50: its animation pointer at 0x88, pivot 0x1d0) */
#else
typedef struct DamageInfo{unsigned char p[0x7c];void*attack;unsigned char p1[0x120];float position[4];}DamageInfo;
#endif
extern void set_damage0(DamageInfo*,DamageInfo*,void*,float*);
void set_damage(DamageInfo*source,DamageInfo*target){set_damage0(source,target,source->attack,source->position);}
void set_damage2(DamageInfo*source,DamageInfo*target,void*attack){set_damage0(source,target,attack,source->position);}
extern int SetArrow2(float*position,void*matrix,void*owner,int mode);
void SetArrow(float*position,void*matrix,void*owner){SetArrow2(position,matrix,owner,0);}
